#include "Config.h"
#include "GameModel.h"
#include "BitmapBrush.h"
#include "EllipseBrush.h"
#include "Favorite.h"
#include "Format.h"
#include "GameController.h"
#include "GameModelException.h"
#include "GameView.h"
#include "Menu.h"
#include "Notification.h"
#include "RectangleBrush.h"
#include "TriangleBrush.h"
#include "QuickOptions.h"
#include "lua/CommandInterface.h"
#include "prefs/GlobalPrefs.h"
#include "client/Client.h"
#include "client/GameSave.h"
#include "client/SaveFile.h"
#include "client/SaveInfo.h"
#include "client/http/ExecVoteRequest.h"
#include "common/platform/Platform.h"
#include "common/clipboard/Clipboard.h"
#include "graphics/Renderer.h"
#include "simulation/Air.h"
#include "simulation/GOLString.h"
#include "simulation/gravity/Gravity.h"
#include "simulation/Simulation.h"
#include "simulation/Snapshot.h"

#include "simulation/magnetics/magnetics.h"
#include "simulation/ElementGraphics.h"
#include "simulation/stress/stress.h"

#include "simulation/ElementClasses.h"
#include "simulation/ElementGraphics.h"
#include "simulation/ToolClasses.h"
#include "gui/game/tool/DecorationTool.h"
#include "gui/game/tool/ElementTool.h"
#include "gui/game/tool/GOLTool.h"
#include "gui/game/tool/PropertyTool.h"
#include "gui/game/tool/SampleTool.h"
#include "gui/game/tool/SignTool.h"
#include "gui/game/tool/WallTool.h"
#include "gui/interface/Engine.h"
#include "gui/dialogues/ErrorMessage.h"
#include <iostream>
#include <algorithm>
#include <optional>


#include "music/music.h"

#include <iostream>
#include <algorithm>

GameModel::GameModel(GameView *newView):
	activeMenu(SC_POWDERS),
	currentBrush(0),
	toolStrength(1.0f),
	redoHistory(nullptr),
	historyPosition(0),
	activeColourPreset(0),
	colourSelector(false),
	colour(255, 0, 0, 255),
	edgeMode(EDGE_VOID),
	ambientAirTemp(R_TEMP + 273.15f),
	edgePressure(0),
	edgeVelocityX(0),
	edgeVelocityY(0),
	vorticityCoeff(0.1f),
	convectionMode(AIRC_BOUSSINESQ),
	decoSpace(DECOSPACE_SRGB),
	view(newView)
{
	sim = Simulation::Factory();
	sim->model = this;
	sim->useLuaCallbacks = true;
	ren = new Renderer();

	activeTools = regularToolset.data();

	std::fill(decoToolset.begin(), decoToolset.end(), nullptr);
	std::fill(regularToolset.begin(), regularToolset.end(), nullptr);

	//Load config into renderer
	auto &prefs = GlobalPrefs::Ref();

	auto handleOldModes = [&prefs](ByteString prefName, ByteString oldPrefName, uint32_t defaultValue, auto setFunc) {
		auto pref = prefs.Get<uint32_t>(prefName);
		if (!pref.has_value())
		{
			auto modes = prefs.Get(oldPrefName, std::vector<unsigned int>{});
			if (modes.size())
			{
				uint32_t mode = 0;
				for (auto partial : modes)
				{
					mode |= partial;
				}
				pref = mode;
			}
			else
			{
				pref = defaultValue;
			}
		}
		setFunc(*pref);
	};
	handleOldModes("Renderer.RenderMode", "Renderer.RenderModes", RENDER_FIRE | RENDER_EFFE | RENDER_BASC, [this](uint32_t renderMode) {
		rendererSettings.renderMode = renderMode;
	});
	handleOldModes("Renderer.DisplayMode", "Renderer.DisplayModes", 0, [this](uint32_t displayMode) {
		rendererSettings.displayMode = displayMode;
	});
	rendererSettings.colorMode = prefs.Get("Renderer.ColourMode", UINT32_C(0));

	rendererSettings.gravityFieldEnabled = prefs.Get("Renderer.GravityField", false);
	rendererSettings.decorationLevel = prefs.Get("Renderer.Decorations", true) ? RendererSettings::decorationEnabled : RendererSettings::decorationDisabled;
	rendererSettings.gridCheckerboard = prefs.Get("Renderer.GridCheckerboard", false);
	threadedRendering = prefs.Get("Renderer.SeparateThread", true);

	//Load config into simulation
	edgeMode = prefs.Get("Simulation.EdgeMode", NUM_EDGEMODES, EDGE_VOID);
	sim->SetEdgeMode(edgeMode);
	ambientAirTemp = float(R_TEMP) + 273.15f;
	{
		auto temp = prefs.Get("Simulation.AmbientAirTemp", ambientAirTemp);
		if (MIN_TEMP <= temp && MAX_TEMP >= temp)
		{
			ambientAirTemp = temp;
		}
	}
	edgePressure = 0;
	{
		auto pres = prefs.Get("Simulation.EdgePressure", edgePressure);
		if (MIN_PRESSURE <= pres && MAX_PRESSURE >= pres)
		{
			edgePressure = pres;
		}
	}
	edgeVelocityX = 0;
	{
		auto vel = prefs.Get("Simulation.EdgeVelocityX", edgeVelocityX);
		if (-MAX_VELOCITY <= vel && MAX_VELOCITY >= vel)
		{
			edgeVelocityX = vel;
		}
	}
	edgeVelocityY = 0;
	{
		auto vel = prefs.Get("Simulation.EdgeVelocityY", edgeVelocityY);
		if (-MAX_VELOCITY <= vel && MAX_VELOCITY >= vel)
		{
			edgeVelocityY = vel;
		}
	}
	sim->air->ambientAirTemp = ambientAirTemp;
	sim->air->edgePressure = edgePressure;
	sim->air->edgeVelocityX = edgeVelocityX;
	sim->air->edgeVelocityY = edgeVelocityY;

	vorticityCoeff = 0.1f; // The default for old saves is 0, but use 0.1 for old configs
	{
		auto vort = prefs.Get("Simulation.VorticityCoeff", vorticityCoeff);
		if (0.0f <= vort && vort <= 1.0f)
		{
			vorticityCoeff = vort;
		}
	}
	sim->air->vorticityCoeff = vorticityCoeff;

	convectionMode = prefs.Get("Simulation.ConvectionMode", NUM_CONVMODES, AIRC_BOUSSINESQ);
	sim->air->convectionMode = convectionMode;

	decoSpace = prefs.Get("Simulation.DecoSpace", NUM_DECOSPACES, DECOSPACE_SRGB);
	sim->SetDecoSpace(decoSpace);
	if (prefs.Get("Simulation.NewtonianGravity", false))
	{
		sim->EnableNewtonianGravity(true);
	}
	sim->aheat_enable = prefs.Get("Simulation.AmbientHeat", 0); // TODO: AmbientHeat enum
	sim->pretty_powder = prefs.Get("Simulation.PrettyPowder", 0); // TODO: PrettyPowder enum
	dimGlowMode = prefs.Get("Renderer.DimGlow", false);
	fasterRenderer = prefs.Get("Renderer.Fast", true);
	SetSoundEnabled(prefs.Get("SoundEnabled", true));

	Favorite::Ref().LoadFavoritesFromPrefs();

	//Load last user
	currentUser = Client::Ref().GetAuthUser();

	perfectCircle = prefs.Get("PerfectCircleBrush", true);
	crosshairInBrush = prefs.Get("Brush.CrosshairInBrush", true);
	hollowBrushes = prefs.Get("Brush.HollowBrushes", true);
	BuildBrushList();

	InitTools();

	//Set default decoration colour
	unsigned char colourR = std::max(std::min(prefs.Get("Decoration.Red", 200), 255), 0);
	unsigned char colourG = std::max(std::min(prefs.Get("Decoration.Green", 100), 255), 0);
	unsigned char colourB = std::max(std::min(prefs.Get("Decoration.Blue", 50), 255), 0);
	unsigned char colourA = std::max(std::min(prefs.Get("Decoration.Alpha", 255), 255), 0);

	SetColourSelectorColour(ui::Colour(colourR, colourG, colourB, colourA));

	colourPresets.push_back(ui::Colour(255, 255, 255));
	colourPresets.push_back(ui::Colour(0, 255, 255));
	colourPresets.push_back(ui::Colour(255, 0, 255));
	colourPresets.push_back(ui::Colour(255, 255, 0));
	colourPresets.push_back(ui::Colour(255, 0, 0));
	colourPresets.push_back(ui::Colour(0, 255, 0));
	colourPresets.push_back(ui::Colour(0, 0, 255));
	colourPresets.push_back(ui::Colour(0, 0, 0));

	undoHistoryLimit = prefs.Get("Simulation.UndoHistoryLimit", 5U);
	// cap due to memory usage (this is about 3.4GB of RAM)
	if (undoHistoryLimit > 200)
		SetUndoHistoryLimit(200);

	mouseClickRequired = prefs.Get("MouseClickRequired", false);
	includePressure = prefs.Get("Simulation.IncludePressure", true);
	temperatureScale = prefs.Get("Renderer.TemperatureScale", NUM_TEMPSCALES, TEMPSCALE_CELSIUS);

	ClearSimulation();
}

GameModel::~GameModel()
{
	auto &prefs = GlobalPrefs::Ref();
	{
		//Save to config:
		Prefs::DeferWrite dw(prefs);
		prefs.Set("Renderer.ColourMode", rendererSettings.colorMode);
		prefs.Set("Renderer.DisplayMode", rendererSettings.displayMode);
		prefs.Set("Renderer.RenderMode", rendererSettings.renderMode);
		prefs.Set("Renderer.GravityField", rendererSettings.gravityFieldEnabled);
		prefs.Set("Renderer.GridCheckerboard", rendererSettings.gridCheckerboard);
		prefs.Set("Renderer.Decorations", GetDecoration());
		prefs.Set("Renderer.DebugMode", rendererSettings.debugLines); //These two should always be equivalent, even though they are different things
		prefs.Set("Simulation.NewtonianGravity", bool(sim->grav));
		prefs.Set("Simulation.AmbientHeat", sim->aheat_enable);
		prefs.Set("Simulation.PrettyPowder", sim->pretty_powder);
		prefs.Set("Decoration.Red", (int)colour.Red);
		prefs.Set("Decoration.Green", (int)colour.Green);
		prefs.Set("Decoration.Blue", (int)colour.Blue);
		prefs.Set("Decoration.Alpha", (int)colour.Alpha);
	}

	sim.reset();
	delete ren;
	//if(activeTools)
	//	delete[] activeTools;
}

std::pair<float, float> GameModel::get_mouse_pos() {
	return std::make_pair(float(rendererSettings.mousePos.X), float(rendererSettings.mousePos.Y));
}

void GameModel::UpdateQuickOptions()
{
	for(std::vector<QuickOption*>::iterator iter = quickOptions.begin(), end = quickOptions.end(); iter != end; ++iter)
	{
		QuickOption * option = *iter;
		option->Update();
	}
}

void GameModel::BuildQuickOptionMenu(GameController * controller)
{
	for(std::vector<QuickOption*>::iterator iter = quickOptions.begin(), end = quickOptions.end(); iter != end; ++iter)
	{
		delete *iter;
	}
	quickOptions.clear();

	quickOptions.push_back(new SandEffectOption(this));
	quickOptions.push_back(new DrawGravOption(this));
	quickOptions.push_back(new DecorationsOption(this));
	quickOptions.push_back(new NGravityOption(this));
	quickOptions.push_back(new AHeatOption(this));
	quickOptions.push_back(new ConsoleShowOption(this, controller));
	quickOptions.push_back(new EMFieldOption(this));
	quickOptions.push_back(new StressOption(this));

	quickOptions.push_back(new StressViewOption(this));
	quickOptions.push_back(new TimeDilationOption(this));
	quickOptions.push_back(new EMFieldElectricOption(this));
	quickOptions.push_back(new EMFieldMagneticOption(this));
	

	notifyQuickOptionsChanged();
	UpdateQuickOptions();
}

void GameModel::BuildBrushList()
{
	ui::Point radius{ 4, 4 };
	if (brushList.size())
		radius = brushList[currentBrush]->GetRadius();
	brushList.clear();

	brushList.push_back(std::make_unique<EllipseBrush>(perfectCircle));
	brushList.push_back(std::make_unique<RectangleBrush>());
	brushList.push_back(std::make_unique<TriangleBrush>());

	//Load more from brushes folder
	for (ByteString brushFile : Platform::DirectorySearch(BRUSH_DIR, "", { ".ptb" }))
	{
		std::vector<char> brushData;
		if (!Platform::ReadFile(brushData, ByteString::Build(BRUSH_DIR, PATH_SEP_CHAR, brushFile)))
		{
			std::cout << "Brushes: Skipping " << brushFile << ". Could not open" << std::endl;
			continue;
		}
		auto dimension = size_t(std::sqrt(brushData.size()));
		if (dimension * dimension != brushData.size())
		{
			std::cout << "Brushes: Skipping " << brushFile << ". Invalid bitmap size" << std::endl;
			continue;
		}
		brushList.push_back(std::make_unique<BitmapBrush>(ui::Point(dimension, dimension), reinterpret_cast<unsigned char const *>(brushData.data())));
	}

	if (hollowBrushes)
	{
		brushList.push_back(std::make_unique<HollowEllipseBrush>(perfectCircle));
		brushList.push_back(std::make_unique<HollowBrush>());
		brushList.push_back(std::make_unique<HollowTriangleBrush>());
		for (unsigned int i = 1; i <= HOLLOW_BRUSHES; i++)
			brushList[brushList.size() - i]->SetHollow(true);
	}

	if (size_t(currentBrush) < brushList.size())
		brushList[currentBrush]->SetRadius(radius);

	for (unsigned int i = 0; i < brushList.size(); i++)
		brushList[i]->SetDrawCrosshair(crosshairInBrush);
	notifyBrushChanged();
}

Tool *GameModel::GetToolFromIdentifier(ByteString const &identifier)
{
	for (auto &ptr : tools)
	{
		if (!ptr)
		{
			continue;
		}
		if (ptr->Identifier == identifier)
		{
			return ptr.get();
		}
	}
	return nullptr;
}

void GameModel::SetEdgeMode(int edgeMode)
{
	this->edgeMode = edgeMode;
	sim->SetEdgeMode(edgeMode);
}

int GameModel::GetEdgeMode()
{
	return this->edgeMode;
}

void GameModel::SetTemperatureScale(TempScale temperatureScale)
{
	this->temperatureScale = temperatureScale;
}

void GameModel::SetThreadedRendering(bool newThreadedRendering)
{
	threadedRendering = newThreadedRendering;
}

void GameModel::SetAmbientAirTemperature(float ambientAirTemp)
{
	this->ambientAirTemp = ambientAirTemp;
	sim->air->ambientAirTemp = ambientAirTemp;
}

float GameModel::GetAmbientAirTemperature()
{
	return this->ambientAirTemp;
}

void GameModel::SetEdgePressure(float edgePressure)
{
	this->edgePressure = edgePressure;
	sim->air->edgePressure = edgePressure;
}

float GameModel::GetEdgePressure()
{
	return this->edgePressure;
}

void GameModel::SetEdgeVelocityX(float edgeVelocityX)
{
	this->edgeVelocityX = edgeVelocityX;
	sim->air->edgeVelocityX = edgeVelocityX;
}

float GameModel::GetEdgeVelocityX()
{
	return this->edgeVelocityX;
}

void GameModel::SetEdgeVelocityY(float edgeVelocityY)
{
	this->edgeVelocityY = edgeVelocityY;
	sim->air->edgeVelocityY = edgeVelocityY;
}

float GameModel::GetEdgeVelocityY()
{
	return this->edgeVelocityY;
}

void GameModel::SetVorticityCoeff(float vorticityCoeff)
{
	this->vorticityCoeff = vorticityCoeff;
	sim->air->vorticityCoeff = vorticityCoeff;
}

float GameModel::GetVorticityCoeff()
{
	return this->vorticityCoeff;
}

void GameModel::SetConvectionMode(int convMode)
{
	this->convectionMode = convMode;
	sim->air->convectionMode = convMode;
}

int GameModel::GetConvectionMode()
{
	return this->convectionMode;
}

void GameModel::SetDecoSpace(int decoSpace)
{
	sim->SetDecoSpace(decoSpace);
	this->decoSpace = sim->deco_space;
}

int GameModel::GetDecoSpace()
{
	return this->decoSpace;
}

std::deque<Snapshot*> GameModel::GetHistory()
{
	return history;
}

unsigned int GameModel::GetHistoryPosition()
{
	return historyPosition;
}

void GameModel::SetHistory(std::deque<Snapshot*> newHistory)
{
	history = newHistory;
}

void GameModel::SetHistoryPosition(unsigned int newHistoryPosition)
{
	historyPosition = newHistoryPosition;
}

Snapshot * GameModel::GetRedoHistory()
{
	return redoHistory;
}

void GameModel::SetRedoHistory(Snapshot * redo)
{
	redoHistory = redo;
}

unsigned int GameModel::GetUndoHistoryLimit()
{
	return undoHistoryLimit;
}

void GameModel::SetUndoHistoryLimit(unsigned int undoHistoryLimit_)
{
	undoHistoryLimit = undoHistoryLimit_;
	GlobalPrefs::Ref().Set("Simulation.UndoHistoryLimit", undoHistoryLimit);
}

void GameModel::SetVote(int direction)
{
	currentSave.queuedVote = direction;
}

void GameModel::Tick()
{
	if (currentSave.execVoteRequest && currentSave.execVoteRequest->CheckDone())
	{
		try
		{
			currentSave.execVoteRequest->Finish();
			currentSave.saveInfo->vote = currentSave.execVoteRequest->Direction();
			notifySaveChanged();
		}
		catch (const http::RequestError &ex)
		{
			new ErrorMessage("Error while voting", ByteString(ex.what()).FromUtf8());
		}
		currentSave.execVoteRequest.reset();
	}
	if (!currentSave.execVoteRequest && currentSave.queuedVote)
	{
		if (currentSave.saveInfo)
		{
			currentSave.execVoteRequest = std::make_unique<http::ExecVoteRequest>(currentSave.saveInfo->GetID(), *currentSave.queuedVote);
			currentSave.execVoteRequest->Start();
		}
		currentSave.queuedVote.reset();
	}
}

Brush &GameModel::GetBrush()
{
	return *brushList[currentBrush];
}

Brush *GameModel::GetBrushByID(int i)
{
	if (i >= 0 && i < (int)brushList.size())
		return brushList[i].get();
	else
		return nullptr;
}

int GameModel::GetBrushIndex(const Brush &brush)
{
	auto it = std::find_if(brushList.begin(), brushList.end(), [&brush](auto &ptr) {
		return ptr.get() == &brush;
	});
	return int(it - brushList.begin());
}

int GameModel::GetBrushID()
{
	return currentBrush;
}

void GameModel::SetBrushID(int i, bool toggle_hollow)
{
	auto prevRadius = brushList[currentBrush]->GetRadius();
	if (toggle_hollow) currentlySelectingHollow = !currentlySelectingHollow;
	if (currentlySelectingHollow && hollowBrushes)
		currentBrush = (brushList.size() - HOLLOW_BRUSHES) + (i - brushList.size() + HOLLOW_BRUSHES + 1) % HOLLOW_BRUSHES;
	else
		currentBrush = i % (hollowBrushes ? brushList.size() - HOLLOW_BRUSHES : brushList.size());
	brushList[currentBrush]->SetRadius(prevRadius);
	notifyBrushChanged();
}

void GameModel::AddObserver(GameView * observer){
	observers.push_back(observer);

	observer->NotifySimulationChanged(this);
	observer->NotifyRendererChanged(this);
	observer->NotifyPausedChanged(this);
	observer->NotifySaveChanged(this);
	observer->NotifyBrushChanged(this);
	observer->NotifyMenuListChanged(this);
	observer->NotifyActiveMenuToolListChanged(this);
	observer->NotifyUserChanged(this);
	observer->NotifyZoomChanged(this);
	observer->NotifyColourSelectorVisibilityChanged(this);
	observer->NotifyColourSelectorColourChanged(this);
	observer->NotifyColourPresetsChanged(this);
	observer->NotifyColourActivePresetChanged(this);
	observer->NotifyQuickOptionsChanged(this);
	observer->NotifyLastToolChanged(this);
	UpdateQuickOptions();
}

void GameModel::SetToolStrength(float value)
{
	toolStrength = value;
}

float GameModel::GetToolStrength()
{
	return toolStrength;
}

void GameModel::SetActiveMenu(int menuID)
{
	activeMenu = menuID;
	notifyActiveMenuToolListChanged();

	if(menuID == SC_DECO)
	{
		if(activeTools != decoToolset.data())
		{
			activeTools = decoToolset.data();
			notifyActiveToolsChanged();
		}
	}
	else
	{
		if(activeTools != regularToolset.data())
		{
			activeTools = regularToolset.data();
			notifyActiveToolsChanged();
		}
	}
}

std::vector<Tool *> GameModel::GetActiveMenuToolList()
{
	std::vector<Tool *> activeMenuToolList;
	if (activeMenu >= 0 && activeMenu < int(menuList.size()))
	{
		activeMenuToolList = menuList[activeMenu]->GetToolList();
	}
	return activeMenuToolList;
}

int GameModel::GetActiveMenu()
{
	return activeMenu;
}

Tool * GameModel::GetActiveTool(int selection)
{
	return activeTools[selection];
}

void GameModel::SetActiveTool(int selection, Tool * tool)
{
	activeTools[selection] = tool;
	rendererSettings.gravityZonesEnabled = false;
	for(int i = 0; i < 3; i++)
	{
		auto *activeTool = activeTools[i];
		if (activeTool && activeTool->Identifier == "DEFAULT_WL_GRVTY")
		{
			rendererSettings.gravityZonesEnabled = true;
		}
	}
	notifyActiveToolsChanged();
}

std::vector<QuickOption*> GameModel::GetQuickOptions()
{
	return quickOptions;
}

std::vector<Menu *> GameModel::GetMenuList()
{
	std::vector<Menu *> ptrs;
	for (auto &ptr : menuList)
	{
		ptrs.push_back(ptr.get());
	}
	return ptrs;
}

SaveInfo *GameModel::GetSave() // non-owning
{
	return currentSave.saveInfo.get();
}

std::unique_ptr<SaveInfo> GameModel::TakeSave()
{
	// we don't notify listeners because we'll get a new save soon anyway
	SaveInfoWrapper empty;
	std::swap(empty, currentSave);
	return std::move(empty.saveInfo);
}

void GameModel::SaveToSimParameters(const GameSave &saveData)
{
	SetPaused(saveData.paused | GetPaused());
	sim->gravityMode = saveData.gravityMode;
	sim->customGravityX = saveData.customGravityX;
	sim->customGravityY = saveData.customGravityY;
	sim->air->airMode = saveData.airMode;
	sim->air->ambientAirTemp = saveData.ambientAirTemp;
	sim->air->edgePressure = saveData.edgePressure;
	sim->air->edgeVelocityX = saveData.edgeVelocityX;
	sim->air->edgeVelocityY = saveData.edgeVelocityY;
	sim->air->vorticityCoeff = saveData.vorticityCoeff;
	sim->air->convectionMode = saveData.convectionMode;
	sim->edgeMode = saveData.edgeMode;
	sim->legacy_enable = saveData.legacyEnable;
	sim->water_equal_test = saveData.waterEEnabled;
	sim->aheat_enable = saveData.aheatEnable;
	sim->EnableNewtonianGravity(saveData.gravityEnable);
	sim->frameCount = saveData.frameCount;
	if (saveData.hasRngState)
	{
		sim->rng.state(saveData.rngState);
	}
	else
	{
		sim->rng = RNG();
	}
	sim->ensureDeterminism = saveData.ensureDeterminism;
}

void GameModel::SetSave(std::unique_ptr<SaveInfo> newSave, bool invertIncludePressure)
{
	currentSave = { std::move(newSave) };
	currentFile.reset();

	if (currentSave.saveInfo && currentSave.saveInfo->GetGameSave())
	{
		auto *saveData = currentSave.saveInfo->GetGameSave();
		SaveToSimParameters(*saveData);
		sim->clear_sim();
		view->PauseRendererThread();
		ren->ClearAccumulation();
		sim->Load(saveData, !invertIncludePressure, { 0, 0 });
		// This save was created before logging existed
		// Add in the correct info
		if (saveData->authors.size() == 0)
		{
			auto gameSave = currentSave.saveInfo->TakeGameSave();
			gameSave->authors["type"] = "save";
			gameSave->authors["id"] = currentSave.saveInfo->id;
			gameSave->authors["username"] = currentSave.saveInfo->userName;
			gameSave->authors["title"] = currentSave.saveInfo->name.ToUtf8();
			gameSave->authors["description"] = currentSave.saveInfo->Description.ToUtf8();
			gameSave->authors["published"] = (int)currentSave.saveInfo->Published;
			gameSave->authors["date"] = (Json::Value::UInt64)currentSave.saveInfo->updatedDate;
			currentSave.saveInfo->SetGameSave(std::move(gameSave));
		}
		// This save was probably just created, and we didn't know the ID when creating it
		// Update with the proper ID
		else if (saveData->authors.get("id", -1) == 0 || saveData->authors.get("id", -1) == -1)
		{
			auto gameSave = currentSave.saveInfo->TakeGameSave();
			gameSave->authors["id"] = currentSave.saveInfo->id;
			currentSave.saveInfo->SetGameSave(std::move(gameSave));
		}
		Client::Ref().OverwriteAuthorInfo(saveData->authors);
	}
	notifySaveChanged();
	UpdateQuickOptions();
}

const SaveFile *GameModel::GetSaveFile() const
{
	return currentFile.get();
}

std::unique_ptr<SaveFile> GameModel::TakeSaveFile()
{
	// we don't notify listeners because we'll get a new save soon anyway
	return std::move(currentFile);
}

void GameModel::SetSaveFile(std::unique_ptr<SaveFile> newSave, bool invertIncludePressure)
{
	currentFile = std::move(newSave);
	currentSave = {};

	if (currentFile && currentFile->GetGameSave())
	{
		auto *saveData = currentFile->GetGameSave();
		SaveToSimParameters(*saveData);
		sim->clear_sim();
		view->PauseRendererThread();
		ren->ClearAccumulation();
		sim->Load(saveData, !invertIncludePressure, { 0, 0 });
		Client::Ref().OverwriteAuthorInfo(saveData->authors);
	}

	notifySaveChanged();
	UpdateQuickOptions();
}

Simulation * GameModel::GetSimulation()
{
	return sim.get();
}

Renderer * GameModel::GetRenderer()
{
	return ren;
}

const std::optional<User> &GameModel::GetUser() const
{
	return currentUser;
}

Tool * GameModel::GetLastTool()
{
	return lastTool;
}

void GameModel::SetLastTool(Tool * newTool)
{
	if(lastTool != newTool)
	{
		lastTool = newTool;
		notifyLastToolChanged();
	}
}

void GameModel::SetZoomEnabled(bool enabled)
{
	view->GetGraphics()->zoomEnabled = enabled;
	notifyZoomChanged();
}

bool GameModel::GetZoomEnabled()
{
	return view->GetGraphics()->zoomEnabled;
}

void GameModel::SetZoomPosition(ui::Point position)
{
	view->GetGraphics()->zoomScopePosition = position;
	notifyZoomChanged();
}

ui::Point GameModel::GetZoomPosition()
{
	return view->GetGraphics()->zoomScopePosition;
}

bool GameModel::MouseInZoom(ui::Point position)
{
	if (!GetZoomEnabled())
		return false;

	int zoomFactor = GetZoomFactor();
	ui::Point zoomWindowPosition = GetZoomWindowPosition();
	ui::Point zoomWindowSize = ui::Point(GetZoomSize()*zoomFactor, GetZoomSize()*zoomFactor);

	if (position.X >= zoomWindowPosition.X && position.Y >= zoomWindowPosition.Y && position.X < zoomWindowPosition.X+zoomWindowSize.X && position.Y < zoomWindowPosition.Y+zoomWindowSize.Y)
		return true;
	return false;
}

ui::Point GameModel::AdjustZoomCoords(ui::Point position)
{
	if (!GetZoomEnabled())
		return position;

	int zoomFactor = GetZoomFactor();
	ui::Point zoomWindowPosition = GetZoomWindowPosition();
	ui::Point zoomWindowSize = ui::Point(GetZoomSize()*zoomFactor, GetZoomSize()*zoomFactor);

	if (position.X >= zoomWindowPosition.X && position.Y >= zoomWindowPosition.Y && position.X < zoomWindowPosition.X+zoomWindowSize.X && position.Y < zoomWindowPosition.Y+zoomWindowSize.Y)
		return ((position-zoomWindowPosition)/GetZoomFactor())+GetZoomPosition();
	return position;
}

void GameModel::SetZoomWindowPosition(ui::Point position)
{
	view->GetGraphics()->zoomWindowPosition = position;
	notifyZoomChanged();
}

ui::Point GameModel::GetZoomWindowPosition()
{
	return view->GetGraphics()->zoomWindowPosition;
}

void GameModel::SetZoomSize(int size)
{
	view->GetGraphics()->zoomScopeSize = size;
	notifyZoomChanged();
}

int GameModel::GetZoomSize()
{
	return view->GetGraphics()->zoomScopeSize;
}

void GameModel::SetZoomFactor(int factor)
{
	view->GetGraphics()->ZFACTOR = factor;
	notifyZoomChanged();
}

int GameModel::GetZoomFactor()
{
	return view->GetGraphics()->ZFACTOR;
}

void GameModel::SetActiveColourPreset(size_t preset)
{
	if (activeColourPreset-1 != preset)
		activeColourPreset = preset+1;
	else
	{
		activeTools[0] = GetToolFromIdentifier("DEFAULT_DECOR_SET");
		notifyActiveToolsChanged();
	}
	notifyColourActivePresetChanged();
}

size_t GameModel::GetActiveColourPreset()
{
	return activeColourPreset-1;
}

void GameModel::SetPresetColour(ui::Colour colour)
{
	if (activeColourPreset > 0 && activeColourPreset <= colourPresets.size())
	{
		colourPresets[activeColourPreset-1] = colour;
		notifyColourPresetsChanged();
	}
}

std::vector<ui::Colour> GameModel::GetColourPresets()
{
	return colourPresets;
}

void GameModel::SetColourSelectorVisibility(bool visibility)
{
	if(colourSelector != visibility)
	{
		colourSelector = visibility;
		notifyColourSelectorVisibilityChanged();
	}
}

bool GameModel::GetColourSelectorVisibility()
{
	return colourSelector;
}

void GameModel::SetColourSelectorColour(ui::Colour colour_)
{
	colour = colour_;

	std::vector<Tool*> tools = GetMenuList()[SC_DECO]->GetToolList();
	for (auto tool : tools)
		static_cast<DecorationTool *>(tool)->Colour = colour;

	notifyColourSelectorColourChanged();
}

ui::Colour GameModel::GetColourSelectorColour()
{
	return colour;
}

void GameModel::SetUser(std::optional<User> user)
{
	currentUser = user;
	//Client::Ref().SetAuthUser(user);
	notifyUserChanged();
}

void GameModel::SetPaused(bool pauseState)
{
	if (!pauseState && sim->debug_nextToUpdate > 0)
	{
		String logmessage = String::Build("Updated particles from #", sim->debug_nextToUpdate, " to end due to unpause");
		UpdateUpTo(NPART);
		Log(logmessage, false);
	}
	if (NOTE::sound_handler)
		pauseState ? NOTE::sound_handler->stop() : NOTE::sound_handler->play();

	paused = pauseState;
	notifyPausedChanged();
}

bool GameModel::GetPaused() const
{
	return paused;
}

void GameModel::SetDecoration(bool decorationState)
{
	auto desiredLevel = decorationState ? RendererSettings::decorationEnabled : RendererSettings::decorationDisabled;
	if (rendererSettings.decorationLevel != desiredLevel)
	{
		rendererSettings.decorationLevel = desiredLevel;
		notifyDecorationChanged();
		UpdateQuickOptions();
		if (decorationState)
			SetInfoTip("Decorations Layer: On");
		else
			SetInfoTip("Decorations Layer: Off");
	}
}

bool GameModel::GetDecoration()
{
	return rendererSettings.decorationLevel != RendererSettings::decorationDisabled;
}

void GameModel::SetAHeatEnable(bool aHeat)
{
	sim->aheat_enable = aHeat;
	UpdateQuickOptions();
	if (aHeat)
		SetInfoTip("Ambient Heat: On");
	else
		SetInfoTip("Ambient Heat: Off");
}

bool GameModel::GetAHeatEnable()
{
	return sim->aheat_enable;
}

void GameModel::ResetAHeat()
{
	sim->air->ClearAirH();
}

void GameModel::SetNewtonianGravity(bool newtonainGravity)
{
	sim->EnableNewtonianGravity(newtonainGravity);
    if (newtonainGravity)
    {
        SetInfoTip("Newtonian Gravity: On");
    }
    else
    {
        SetInfoTip("Newtonian Gravity: Off");
    }
    UpdateQuickOptions();
}

bool GameModel::GetNewtonianGrvity()
{
    return bool(sim->grav);
}

void GameModel::ShowGravityGrid(bool showGrid)
{
	rendererSettings.gravityFieldEnabled = showGrid;
	if (showGrid)
		SetInfoTip("Gravity Grid: On");
	else
		SetInfoTip("Gravity Grid: Off");
}

bool GameModel::GetGravityGrid()
{
	return rendererSettings.gravityFieldEnabled;
}

void GameModel::ShowGridCheckerboard(bool enableCheckerboard)
{
	rendererSettings.gridCheckerboard = enableCheckerboard;
}

bool GameModel::GetGridCheckerboard()
{
	return rendererSettings.gridCheckerboard;
}

void GameModel::ShowTimeDilation(bool show) {
	ren->timeDilationFieldEnabled = show;
	if (show)
		SetInfoTip("Draw Time Dilation: On");
	else
		SetInfoTip("Draw Time Dilation: Off");
}

bool GameModel::GetElectricField() {
	return ren->electricFieldEnabled;
}
void GameModel::ShowElectricField(bool show) {
	ren->electricFieldEnabled = show;
	SetInfoTip(show ? String("Draw Electric Field: On") : String("Draw Electric Field: Off"));
}
bool GameModel::GetMagneticField() {
	return ren->magneticFieldEnabled;
}
void GameModel::ShowMagneticField(bool show) {
	ren->magneticFieldEnabled = show;
	SetInfoTip(show ? String("Draw Magnetic Field: On") : String("Draw Magnetic Field: Off"));
}
bool GameModel::GetEMEnabled() {
	return sim->emfield->isEnabled;
}
void GameModel::SetEMEnabled(bool show) {
	sim->emfield->isEnabled = show;
	SetInfoTip(show ? String("Electromagnetism: On") : String("Electromagnetism: Off"));
}
void GameModel::ToggleStress(bool enabled) {
	sim->stressField->enabled = enabled;
	SetInfoTip(enabled ? String("Stress Simulation: On") : String("Stress Simulation: Off"));
}
bool GameModel::GetStress() {
	return sim->stressField->enabled;
}
void GameModel::ToggleStressView(bool enabled) {
	ren->stressFieldEnabled = enabled;
	SetInfoTip(enabled ? String("Stress View: On") : String("Stress View: Off"));
}
bool GameModel::GetStressView() {
	return ren->stressFieldEnabled;
}

bool GameModel::GetTimeDilation() {
	return ren->timeDilationFieldEnabled;
}


void GameModel::FrameStep(int frames)
{
	queuedFrames += frames;
}

void GameModel::ClearSimulation()
{
	//Load defaults
	sim->gravityMode = GRAV_VERTICAL;
	sim->customGravityX = 0.0f;
	sim->customGravityY = 0.0f;
	sim->air->airMode = AIR_ON;
	sim->legacy_enable = false;
	sim->water_equal_test = false;
	sim->SetEdgeMode(edgeMode);
	sim->air->ambientAirTemp = ambientAirTemp;
	sim->air->edgePressure = edgePressure;
	sim->air->edgeVelocityX = edgeVelocityX;
	sim->air->edgeVelocityY = edgeVelocityY;
	sim->air->vorticityCoeff = vorticityCoeff;
	sim->air->convectionMode = convectionMode;

	sim->clear_sim();
	ren->ClearAccumulation();
	Client::Ref().ClearAuthorInfo();

	notifySaveChanged();
	UpdateQuickOptions();
}

void GameModel::SetPlaceSave(std::unique_ptr<GameSave> save)
{
	transformedPlaceSave.reset();
	placeSave = std::move(save);
	notifyPlaceSaveChanged();
	if (placeSave && placeSave->missingElements)
	{
		Log("Paste content has missing custom elements", false);
	}
}

void GameModel::TransformPlaceSave(Mat2<int> transform, Vec2<int> nudge)
{
	if (placeSave)
	{
		transformedPlaceSave = std::make_unique<GameSave>(*placeSave);
		transformedPlaceSave->Transform(transform, nudge);
	}
	notifyTransformedPlaceSaveChanged();
}

void GameModel::SetClipboard(std::unique_ptr<GameSave> save)
{
	Clipboard::SetClipboardData(std::move(save));
}

const GameSave *GameModel::GetClipboard() const
{
	return Clipboard::GetClipboardData();
}

const GameSave *GameModel::GetTransformedPlaceSave() const
{
	return transformedPlaceSave.get();
}

void GameModel::Log(String message, bool printToFile)
{
	if (logSink)
	{
		logSink(message);
	}
	else
	{
		consoleLog.push_front(message);
		if(consoleLog.size()>100)
			consoleLog.pop_back();
		notifyLogChanged(message);
	}
	if (printToFile)
		std::cout << format::CleanString(message, false, true, false).ToUtf8() << std::endl;
}

std::deque<String> GameModel::GetLog()
{
	return consoleLog;
}

std::vector<Notification*> GameModel::GetNotifications()
{
	return notifications;
}

void GameModel::AddNotification(Notification * notification)
{
	notifications.push_back(notification);
	notifyNotificationsChanged();
}

void GameModel::RemoveNotification(Notification * notification)
{
	for(std::vector<Notification*>::iterator iter = notifications.begin(); iter != notifications.end(); ++iter)
	{
		if(*iter == notification)
		{
			delete *iter;
			notifications.erase(iter);
			break;
		}
	}
	notifyNotificationsChanged();
}

void GameModel::SetToolTip(String text)
{
	toolTip = text;
	notifyToolTipChanged();
}

void GameModel::SetInfoTip(String text)
{
	infoTip = text;
	notifyInfoTipChanged();
}

String GameModel::GetToolTip()
{
	return toolTip;
}

String GameModel::GetInfoTip()
{
	return infoTip;
}

void GameModel::notifyNotificationsChanged()
{
	for (std::vector<GameView*>::iterator iter = observers.begin(); iter != observers.end(); ++iter)
	{
		(*iter)->NotifyNotificationsChanged(this);
	}
}

void GameModel::notifyColourPresetsChanged()
{
	for (std::vector<GameView*>::iterator iter = observers.begin(); iter != observers.end(); ++iter)
	{
		(*iter)->NotifyColourPresetsChanged(this);
	}
}

void GameModel::notifyColourActivePresetChanged()
{
	for (std::vector<GameView*>::iterator iter = observers.begin(); iter != observers.end(); ++iter)
	{
		(*iter)->NotifyColourActivePresetChanged(this);
	}
}

void GameModel::notifyColourSelectorColourChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyColourSelectorColourChanged(this);
	}
}

void GameModel::notifyColourSelectorVisibilityChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyColourSelectorVisibilityChanged(this);
	}
}

void GameModel::notifyRendererChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyRendererChanged(this);
	}
}

void GameModel::notifySaveChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifySaveChanged(this);
	}
}

void GameModel::notifySimulationChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifySimulationChanged(this);
	}
}

void GameModel::notifyPausedChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyPausedChanged(this);
	}
}

void GameModel::notifyDecorationChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		//observers[i]->NotifyPausedChanged(this);
	}
}

void GameModel::notifyBrushChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyBrushChanged(this);
	}
}

void GameModel::notifyMenuListChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyMenuListChanged(this);
	}
}

void GameModel::notifyActiveMenuToolListChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyActiveMenuToolListChanged(this);
	}
}

void GameModel::notifyActiveToolsChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyActiveToolsChanged(this);
	}
}

void GameModel::notifyUserChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyUserChanged(this);
	}
}

void GameModel::notifyZoomChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyZoomChanged(this);
	}
}

void GameModel::notifyPlaceSaveChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyPlaceSaveChanged(this);
	}
}

void GameModel::notifyTransformedPlaceSaveChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyTransformedPlaceSaveChanged(this);
	}
}

void GameModel::notifyLogChanged(String entry)
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyLogChanged(this, entry);
	}
}

void GameModel::notifyInfoTipChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyInfoTipChanged(this);
	}
}

void GameModel::notifyToolTipChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyToolTipChanged(this);
	}
}

void GameModel::notifyQuickOptionsChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyQuickOptionsChanged(this);
	}
}

void GameModel::notifyLastToolChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifyLastToolChanged(this);
	}
}

bool GameModel::GetMouseClickRequired()
{
	return mouseClickRequired;
}

void GameModel::SetMouseClickRequired(bool mouseClickRequired)
{
	this->mouseClickRequired = mouseClickRequired;
}

bool GameModel::GetIncludePressure()
{
	return includePressure;
}

void GameModel::SetIncludePressure(bool includePressure)
{
	this->includePressure = includePressure;
}

void GameModel::SetPerfectCircle(bool perfectCircle)
{
	if (perfectCircle != this->perfectCircle)
	{
		this->perfectCircle = perfectCircle;
		BuildBrushList();
	}
}

void GameModel::SetCrosshairInBrush(bool t)
{
	if (t != crosshairInBrush)
	{
		crosshairInBrush = t;
		BuildBrushList();
	}
}

void GameModel::SetHollowBrushes(bool t)
{
	if (t != hollowBrushes)
	{
		hollowBrushes = t;
		BuildBrushList();
	}
}

void GameModel::SetSoundEnabled(bool t)
{
	soundEnabled = t;
	NOTE::enabled = t;
	if (NOTE::sound_handler)
		!t ? NOTE::sound_handler->play() : NOTE::sound_handler->stop();
}

bool GameModel::AddCustomGol(String ruleString, String nameString, RGB color1, RGB color2)
{
	if (auto gd = CheckCustomGol(ruleString, nameString, color1, color2))
	{
		auto &sd = SimulationData::Ref();
		auto newCustomGol = sd.GetCustomGol();
		newCustomGol.push_back(*gd);
		sd.SetCustomGOL(newCustomGol);
		AllocCustomGolTool(*gd);
		SaveCustomGol();
		BuildMenus();
		return true;
	}
	return false;
}

bool GameModel::RemoveCustomGol(const ByteString &identifier)
{
	bool removedAny = false;
	std::vector<CustomGOLData> newCustomGol;
	auto &sd = SimulationData::Ref();
	for (auto gol : sd.GetCustomGol())
	{
		if ("DEFAULT_PT_LIFECUST_" + gol.nameString == identifier.FromUtf8())
		{
			removedAny = true;
		}
		else
		{
			newCustomGol.push_back(gol);
		}
	}
	if (removedAny)
	{
		sd.SetCustomGOL(newCustomGol);
		FreeTool(GetToolFromIdentifier(identifier));
		BuildMenus();
		SaveCustomGol();
	}
	return removedAny;
}

void GameModel::LoadCustomGol()
{
	auto &prefs = GlobalPrefs::Ref();
	auto customGOLTypes = prefs.Get("CustomGOL.Types", std::vector<ByteString>{});
	bool removedAny = false;
	std::vector<CustomGOLData> newCustomGol;
	for (auto gol : customGOLTypes)
	{
		auto parts = gol.FromUtf8().PartitionBy(' ');
		if (parts.size() != 4)
		{
			removedAny = true;
			continue;
		}
		auto nameString = parts[0];
		auto ruleString = parts[1];
		auto &colour1String = parts[2];
		auto &colour2String = parts[3];
		RGB color1;
		RGB color2;
		try
		{
			color1 = RGB::Unpack(colour1String.ToNumber<int>());
			color2 = RGB::Unpack(colour2String.ToNumber<int>());
		}
		catch (std::exception &)
		{
			removedAny = true;
			continue;
		}
		if (auto gd = CheckCustomGol(ruleString, nameString, color1, color2))
		{
			newCustomGol.push_back(*gd);
			AllocCustomGolTool(*gd);
		}
		else
		{
			removedAny = true;
		}
	}
	auto &sd = SimulationData::Ref();
	sd.SetCustomGOL(newCustomGol);
	if (removedAny)
	{
		SaveCustomGol();
	}
}

void GameModel::SaveCustomGol()
{
	auto &prefs = GlobalPrefs::Ref();
	std::vector<ByteString> newCustomGOLTypes;
	auto &sd = SimulationData::Ref();
	for (auto &gd : sd.GetCustomGol())
	{
		StringBuilder sb;
		sb << gd.nameString << " " << SerialiseGOLRule(gd.rule) << " " << gd.colour1.Pack() << " " << gd.colour2.Pack();
		newCustomGOLTypes.push_back(sb.Build().ToUtf8());
	}
	prefs.Set("CustomGOL.Types", newCustomGOLTypes);
}

std::optional<CustomGOLData> GameModel::CheckCustomGol(String ruleString, String nameString, RGB color1, RGB color2)
{
	if (!ValidateGOLName(nameString))
	{
		return std::nullopt;
	}
	auto rule = ParseGOLString(ruleString);
	if (rule == -1)
	{
		return std::nullopt;
	}
	auto &sd = SimulationData::Ref();
	for (auto &gd : sd.GetCustomGol())
	{
		if (gd.nameString == nameString)
		{
			return std::nullopt;
		}
	}
	return CustomGOLData{ rule, color1, color2, nameString };
}

void GameModel::UpdateUpTo(int upTo)
{
	FrameTime::Span span(frameTime.get(), "GameModel::UpdateUpTo");
	if (upTo < sim->debug_nextToUpdate)
	{
		upTo = NPART;
	}
	if (sim->debug_nextToUpdate == 0)
	{
		BeforeSim();
	}
	sim->UpdateParticles(sim->debug_nextToUpdate, upTo);
	if (queuedFrames)
	{
		queuedFrames--;
	}
	if (upTo < NPART)
	{
		sim->debug_nextToUpdate = upTo;
	}
	else
	{
		AfterSim();
		sim->debug_nextToUpdate = 0;
	}
}

void GameModel::BeforeSim()
{
	FrameTime::Span span(frameTime.get(), "GameModel::BeforeSim");
	auto willUpdate = IsSimRunning();
	if (willUpdate)
	{
		CommandInterface::Ref().HandleEvent(BeforeSimEvent{});
	}
	sim->BeforeSim(willUpdate);
}

void GameModel::AfterSim()
{
	FrameTime::Span span(frameTime.get(), "GameModel::AfterSim");
	sim->AfterSim();
	CommandInterface::Ref().HandleEvent(AfterSimEvent{});
}

Tool *GameModel::GetToolByIndex(int index)
{
	if (index < 0 || index >= int(tools.size()))
	{
		return nullptr;
	}
	return tools[index].get();
}

void GameModel::SanitizeToolsets()
{
	if (!decoToolset   [0]) decoToolset   [0] = GetToolFromIdentifier("DEFAULT_DECOR_SET");
	if (!decoToolset   [1]) decoToolset   [1] = GetToolFromIdentifier("DEFAULT_DECOR_CLR");
	if (!decoToolset   [2]) decoToolset   [2] = GetToolFromIdentifier("DEFAULT_UI_SAMPLE");
	if (!decoToolset   [3]) decoToolset   [3] = GetToolFromIdentifier("DEFAULT_PT_NONE"  );
	if (!regularToolset[0]) regularToolset[0] = GetToolFromIdentifier("DEFAULT_PT_DUST"  );
	if (!regularToolset[1]) regularToolset[1] = GetToolFromIdentifier("DEFAULT_PT_NONE"  );
	if (!regularToolset[2]) regularToolset[2] = GetToolFromIdentifier("DEFAULT_UI_SAMPLE");
	if (!regularToolset[3]) regularToolset[3] = GetToolFromIdentifier("DEFAULT_PT_NONE"  );
	if (!lastTool)
	{
		lastTool = activeTools[0];
	}
}

void GameModel::DeselectTool(ByteString identifier)
{
	auto *tool = GetToolFromIdentifier(identifier);
	for (auto &slot : decoToolset)
	{
		if (slot == tool)
		{
			slot = nullptr;
		}
	}
	for (auto &slot : regularToolset)
	{
		if (slot == tool)
		{
			slot = nullptr;
		}
	}
	if (lastTool == tool)
	{
		lastTool = nullptr;
	}
	SanitizeToolsets();
}

void GameModel::AllocTool(std::unique_ptr<Tool> tool)
{
	std::optional<int> index;
	for (int i = 0; i < int(tools.size()); ++i)
	{
		if (!tools[i])
		{
			index = i;
			break;
		}
	}
	if (!index)
	{
		index = int(tools.size());
		tools.emplace_back();
	}
	GameController::Ref().SetToolIndex(tool->Identifier, *index);
	tools[*index] = std::move(tool);
}

void GameModel::FreeTool(Tool *tool)
{
	auto index = GetToolIndex(tool);
	if (!index)
	{
		return;
	}
	auto &ptr = tools[*index];
	DeselectTool(ptr->Identifier);
	GameController::Ref().SetToolIndex(ptr->Identifier, std::nullopt);
	ptr.reset();
}

std::optional<int> GameModel::GetToolIndex(Tool *tool)
{
	if (tool)
	{
		for (int i = 0; i < int(tools.size()); ++i)
		{
			if (tools[i].get() == tool)
			{
				return i;
			}
		}
	}
	return std::nullopt;
}

void GameModel::AllocCustomGolTool(const CustomGOLData &gd)
{
	auto tool = std::make_unique<ElementTool>(PMAP(gd.rule, PT_LIFE), gd.nameString, "Custom GOL type: " + SerialiseGOLRule(gd.rule), gd.colour1, "DEFAULT_PT_LIFECUST_" + gd.nameString.ToAscii(), nullptr);
	tool->MenuSection = SC_LIFE;
	AllocTool(std::move(tool));
}

void GameModel::UpdateElementTool(int element)
{
	auto &sd = SimulationData::Ref();
	auto &elements = sd.elements;
	auto &elem = elements[element];
	auto *tool = GetToolFromIdentifier(elem.Identifier);
	tool->Name = elem.Name;
	tool->Description = elem.Description;
	tool->Colour = elem.Colour;
	tool->textureGen = elem.IconGenerator;
	tool->MenuSection = elem.MenuSection;
	tool->MenuVisible = elem.MenuVisible;
	tool->MenuSort = elem.MenuSort;
}

void GameModel::AllocElementTool(int element)
{
	auto &sd = SimulationData::Ref();
	auto &elements = sd.elements;
	auto &elem = elements[element];
	switch (element)
	{
	case PT_LIGH:
		AllocTool(std::make_unique<Element_LIGH_Tool>(element, elem.Identifier));
		break;

	case PT_TESC:
		AllocTool(std::make_unique<Element_TESC_Tool>(element, elem.Identifier));
		break;

	case PT_STKM:
	case PT_FIGH:
	case PT_STKM2:
		AllocTool(std::make_unique<PlopTool>(element, elem.Identifier));
		break;

	default:
		AllocTool(std::make_unique<ElementTool>(element, elem.Identifier));
		break;
	}
	UpdateElementTool(element);
}

void GameModel::InitTools()
{
	auto &sd = SimulationData::Ref();
	auto &elements = sd.elements;
	auto &builtinGol = SimulationData::builtinGol;
	for (int i = 0; i < PT_NUM; ++i)
	{
		if (elements[i].Enabled)
		{
			AllocElementTool(i);
		}
	}
	for (int i = 0; i < NGOL; ++i)
	{
		auto tool = std::make_unique<ElementTool>(PMAP(i, PT_LIFE), builtinGol[i].name, builtinGol[i].description, builtinGol[i].colour, "DEFAULT_PT_LIFE_" + builtinGol[i].name.ToAscii());
		tool->MenuSection = SC_LIFE;
		AllocTool(std::move(tool));
	}
	for (int i = 0; i < UI_WALLCOUNT; ++i)
	{
		auto tool = std::make_unique<WallTool>(i, sd.wtypes[i].descs, sd.wtypes[i].colour, sd.wtypes[i].identifier, sd.wtypes[i].textureGen);
		tool->MenuSection = SC_WALL;
		AllocTool(std::move(tool));
	}
	for (auto &tool : ::GetTools())
	{
		AllocTool(std::make_unique<SimTool>(tool));
	}
	AllocTool(std::make_unique<DecorationTool>(view, DECO_ADD     , "ADD" , "Colour blending: Add."                         , 0x000000_rgb, "DEFAULT_DECOR_ADD" ));
	AllocTool(std::make_unique<DecorationTool>(view, DECO_SUBTRACT, "SUB" , "Colour blending: Subtract."                    , 0x000000_rgb, "DEFAULT_DECOR_SUB" ));
	AllocTool(std::make_unique<DecorationTool>(view, DECO_MULTIPLY, "MUL" , "Colour blending: Multiply."                    , 0x000000_rgb, "DEFAULT_DECOR_MUL" ));
	AllocTool(std::make_unique<DecorationTool>(view, DECO_DIVIDE  , "DIV" , "Colour blending: Divide."                      , 0x000000_rgb, "DEFAULT_DECOR_DIV" ));
	AllocTool(std::make_unique<DecorationTool>(view, DECO_SMUDGE  , "SMDG", "Smudge tool, blends surrounding deco together.", 0x000000_rgb, "DEFAULT_DECOR_SMDG"));
	AllocTool(std::make_unique<DecorationTool>(view, DECO_CLEAR   , "CLR" , "Erase any set decoration."                     , 0x000000_rgb, "DEFAULT_DECOR_CLR" ));
	AllocTool(std::make_unique<DecorationTool>(view, DECO_DRAW     , "SET" , "Draw decoration (No blending)."                             , 0x000000_rgb, "DEFAULT_DECOR_SET"      ));
	AllocTool(std::make_unique<DecorationTool>(view, DECO_NOISE    , "NOIS", "Apply noise to deco."                                       , 0x000000_rgb, "DEFAULT_DECOR_NOISE"    ));
	AllocTool(std::make_unique<DecorationTool>(view, DECO_DODGE    , "DODG", "Lighten region."                                            , 0x000000_rgb, "DEFAULT_DECOR_DODGE"    ));
	AllocTool(std::make_unique<DecorationTool>(view, DECO_BURN     , "BURN", "Darken region."                                             , 0x000000_rgb, "DEFAULT_DECOR_BURN"     ));
	AllocTool(std::make_unique<DecorationTool>(view, DECO_SPONGE   , "SPNG", "Decrease color saturation."                                 , 0x000000_rgb, "DEFAULT_DECOR_SPONGE"   ));
	AllocTool(std::make_unique<DecorationTool>(view, DECO_SATURATE , "SATR", "Increase color saturation."                                 , 0x000000_rgb, "DEFAULT_DECOR_SATURATE" ));
	AllocTool(std::make_unique<DecorationTool>(view, DECO_OVERLAY  , "OVLY", "Color blending: Overlay"                                    , 0x000000_rgb, "DEFAULT_DECOR_OVERLAY"  ));
	AllocTool(std::make_unique<DecorationTool>(view, DECO_MULTIPLY2, "MUL2", "Color blending: Multiply (Like most art programs)"          , 0x000000_rgb, "DEFAULT_DECOR_MULTIPLY2"));
	AllocTool(std::make_unique<DecorationTool>(view, DECO_SCREEN   , "SCRN", "Color blending: Screen"                                     , 0x000000_rgb, "DEFAULT_DECOR_SCREEN"   ));
	AllocTool(std::make_unique<PropertyTool>(*this));
	AllocTool(std::make_unique<SignTool>(*this));
	AllocTool(std::make_unique<SampleTool>(*this));
	AllocTool(std::make_unique<GOLTool>(*this));
	AllocTool(std::make_unique<TransformTool>(this));
	AllocTool(std::make_unique<ConfigTool>(this));
	AllocTool(std::make_unique<TextTool>(this));
	AllocTool(std::make_unique<RulerTool>(this));
	AllocTool(std::make_unique<PropertyTool2>());
	LoadCustomGol();

	SanitizeToolsets();
	lastTool = activeTools[0];
	SetCracker1000Elements(GlobalPrefs::Ref().Get("cracker1000.elements", false));
}

void GameModel::SetCracker1000Elements(bool enabled)
{
	static constexpr int cracker1000Ids[] = {
		PT_FNTC, PT_FPTC, PT_LED, PT_TIMC, PT_CWIR, PT_TMPS, PT_GSNS, PT_ECLR,
		PT_PPTI, PT_PPTO, PT_PCON, PT_AMBE, PT_COND, PT_CLNT, PT_DMRN, PT_WALL,
		PT_CHLR, PT_ACTY, PT_GRPH, PT_RUBR, PT_DFOM, PT_CLRC, PT_ALMP, PT_FUEL,
		PT_QGPP, PT_PRMT, PT_ELEX, PT_CEXP, PT_UVRD, PT_SUN, PT_PROJ, PT_BFLM,
		PT_CR_PINV, PT_CR_CSNS, PT_CR_MGNT, PT_CR_COPR, PT_CR_CMNT, PT_CR_CLUD,
		PT_CR_RADN, PT_CR_NAPM, PT_CR_MISL, PT_CR_PHOS, PT_CR_NTRG, PT_CR_ALUM,
	};
	auto &sd = SimulationData::Ref();
	for (int id : cracker1000Ids)
	{
		sd.elements[id].MenuVisible = enabled ? 1 : 0;
		if (auto *tool = GetToolFromIdentifier(sd.elements[id].Identifier))
		{
			tool->MenuVisible = enabled ? 1 : 0;
		}
	}
	BuildMenus();
}

void GameModel::BuildMenus()
{
	auto &sd = SimulationData::Ref();

	menuList.clear();
	for (auto &section : sd.msections)
	{
		menuList.push_back(std::make_unique<Menu>(section.icon, section.name, section.doshow));
	}

	for (auto &tool : tools)
	{
		if (!tool)
		{
			continue;
		}
		if (tool->MenuSection >= 0 && tool->MenuSection < int(sd.msections.size()) && tool->MenuVisible)
		{
			menuList[tool->MenuSection]->AddTool(tool.get());
		}
	}

	for (auto &fav : Favorite::Ref().GetFavoritesList())
	{
		if (auto *tool = GetToolFromIdentifier(fav))
		{
			menuList[SC_FAVORITES]->AddTool(tool);
		}
	}

	notifyMenuListChanged();
	notifyActiveMenuToolListChanged();
	notifyActiveToolsChanged();
	notifyLastToolChanged();
}
