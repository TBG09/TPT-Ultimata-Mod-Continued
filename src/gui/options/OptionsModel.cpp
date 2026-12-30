#include "OptionsModel.h"
#include "lua/CommandInterface.h"
#include "OptionsView.h"
#include "simulation/Simulation.h"
#include "simulation/Air.h"
#include "simulation/gravity/Gravity.h"
#include "prefs/GlobalPrefs.h"
#include "common/clipboard/Clipboard.h"
#include "gui/interface/Engine.h"
#include "gui/game/GameModel.h"
#include <algorithm>
#include "gui/game/GameView.h"
#include "client/Client.h"

OptionsModel::OptionsModel(GameModel * gModel_) {
	gModel = gModel_;
	sim = gModel->GetSimulation();
}

void OptionsModel::AddObserver(OptionsView* view)
{
	observers.push_back(view);
	view->NotifySettingsChanged(this);
}

bool OptionsModel::GetHeatSimulation()
{
	return sim->legacy_enable?false:true;
}

void OptionsModel::SetHeatSimulation(bool state)
{
	sim->legacy_enable = state?0:1;
	notifySettingsChanged();
}

bool OptionsModel::GetAmbientHeatSimulation()
{
	return sim->aheat_enable?true:false;
}

void OptionsModel::SetAmbientHeatSimulation(bool state)
{
	sim->aheat_enable = state?1:0;
	notifySettingsChanged();
}

bool OptionsModel::GetNewtonianGravity()
{
	return bool(sim->grav);
}

void OptionsModel::SetNewtonianGravity(bool state)
{
	sim->EnableNewtonianGravity(state);
	notifySettingsChanged();
}

bool OptionsModel::GetWaterEqualisation()
{
	return sim->water_equal_test?true:false;
}

void OptionsModel::SetWaterEqualisation(bool state)
{
	sim->water_equal_test = state?1:0;
	notifySettingsChanged();
}

int OptionsModel::GetAirMode()
{
	return sim->air->airMode;
}
void OptionsModel::SetAirMode(int airMode)
{
	sim->air->airMode = airMode;
	notifySettingsChanged();
}

int OptionsModel::GetEdgeMode()
{
	return gModel->GetSimulation()->edgeMode;
}
void OptionsModel::SetEdgeMode(int edgeMode)
{
	GlobalPrefs::Ref().Set("Simulation.EdgeMode", edgeMode);
	gModel->SetEdgeMode(edgeMode);
	notifySettingsChanged();
}

TempScale OptionsModel::GetTemperatureScale()
{
	return gModel->GetTemperatureScale();
}
void OptionsModel::SetTemperatureScale(TempScale temperatureScale)
{
	GlobalPrefs::Ref().Set("Renderer.TemperatureScale", int(temperatureScale));
	gModel->SetTemperatureScale(temperatureScale);
	notifySettingsChanged();
}

int OptionsModel::GetThreadedRendering()
{
	return gModel->GetThreadedRendering();
}

void OptionsModel::SetThreadedRendering(bool newThreadedRendering)
{
	GlobalPrefs::Ref().Set("Renderer.SeparateThread", newThreadedRendering);
	gModel->SetThreadedRendering(newThreadedRendering);
	notifySettingsChanged();
}

float OptionsModel::GetAmbientAirTemperature()
{
	return gModel->GetSimulation()->air->ambientAirTemp;
}
void OptionsModel::SetAmbientAirTemperature(float ambientAirTemp)
{
	GlobalPrefs::Ref().Set("Simulation.AmbientAirTemp", ambientAirTemp);
	gModel->SetAmbientAirTemperature(ambientAirTemp);
	notifySettingsChanged();
}

float OptionsModel::GetEdgePressure()
{
	return gModel->GetSimulation()->air->edgePressure;
}
void OptionsModel::SetEdgePressure(float edgePressure)
{
	GlobalPrefs::Ref().Set("Simulation.EdgePressure", edgePressure);
	gModel->SetEdgePressure(edgePressure);
	notifySettingsChanged();
}

float OptionsModel::GetEdgeVelocityX()
{
	return gModel->GetSimulation()->air->edgeVelocityX;
}
void OptionsModel::SetEdgeVelocityX(float edgeVelocityX)
{
	GlobalPrefs::Ref().Set("Simulation.EdgeVelocityX", edgeVelocityX);
	gModel->SetEdgeVelocityX(edgeVelocityX);
	notifySettingsChanged();
}

float OptionsModel::GetEdgeVelocityY()
{
	return gModel->GetSimulation()->air->edgeVelocityY;
}
void OptionsModel::SetEdgeVelocityY(float edgeVelocityY)
{
	GlobalPrefs::Ref().Set("Simulation.EdgeVelocityY", edgeVelocityY);
	gModel->SetEdgeVelocityY(edgeVelocityY);
	notifySettingsChanged();
}

float OptionsModel::GetVorticityCoeff()
{
	return gModel->GetSimulation()->air->vorticityCoeff;
}
void OptionsModel::SetVorticityCoeff(float vorticityCoeff)
{
	GlobalPrefs::Ref().Set("Simulation.VorticityCoeff", vorticityCoeff);
	gModel->SetVorticityCoeff(vorticityCoeff);
	notifySettingsChanged();
}

int OptionsModel::GetConvectionMode()
{
	return gModel->GetSimulation()->air->convectionMode;
}
void OptionsModel::SetConvectionMode(int convMode)
{
	GlobalPrefs::Ref().Set("Simulation.ConvectionMode", convMode);
	gModel->SetConvectionMode(convMode);
	notifySettingsChanged();
}

int OptionsModel::GetGravityMode()
{
	return sim->gravityMode;
}
void OptionsModel::SetGravityMode(int gravityMode)
{
	sim->gravityMode = gravityMode;
	notifySettingsChanged();
}

float OptionsModel::GetCustomGravityX()
{
	return sim->customGravityX;
}

void OptionsModel::SetCustomGravityX(float x)
{
	sim->customGravityX = x;
	notifySettingsChanged();
}

float OptionsModel::GetCustomGravityY()
{
	return sim->customGravityY;
}

void OptionsModel::SetCustomGravityY(float y)
{
	sim->customGravityY = y;
	notifySettingsChanged();
}

int OptionsModel::GetScale()
{
	return ui::Engine::Ref().GetScale();
}

void OptionsModel::SetScale(int scale)
{
	ui::Engine::Ref().SetScale(scale);
	GlobalPrefs::Ref().Set("Scale", int(scale));
	notifySettingsChanged();
}

bool OptionsModel::GetGraveExitsConsole()
{
	return ui::Engine::Ref().GraveExitsConsole;
}

void OptionsModel::SetGraveExitsConsole(bool graveExitsConsole)
{
	ui::Engine::Ref().GraveExitsConsole = graveExitsConsole;
	GlobalPrefs::Ref().Set("GraveExitsConsole", graveExitsConsole);
	notifySettingsChanged();
}

bool OptionsModel::GetNativeClipoard()
{
	return Clipboard::GetEnabled();
}

void OptionsModel::SetNativeClipoard(bool nativeClipoard)
{
	Clipboard::SetEnabled(nativeClipoard);
	GlobalPrefs::Ref().Set("NativeClipboard.Enabled", nativeClipoard);
	notifySettingsChanged();
}

bool OptionsModel::GetResizable()
{
	return ui::Engine::Ref().GetResizable();
}

void OptionsModel::SetResizable(bool resizable)
{
	ui::Engine::Ref().SetResizable(resizable);
	GlobalPrefs::Ref().Set("Resizable", resizable);
	notifySettingsChanged();
}

bool OptionsModel::GetFullscreen()
{
	return ui::Engine::Ref().GetFullscreen();
}
void OptionsModel::SetFullscreen(bool fullscreen)
{
	ui::Engine::Ref().SetFullscreen(fullscreen);
	GlobalPrefs::Ref().Set("Fullscreen", fullscreen);
	notifySettingsChanged();
}

bool OptionsModel::GetChangeResolution()
{
	return ui::Engine::Ref().GetChangeResolution();
}

void OptionsModel::SetChangeResolution(bool newChangeResolution)
{
	ui::Engine::Ref().SetChangeResolution(newChangeResolution);
	GlobalPrefs::Ref().Set("AltFullscreen", newChangeResolution);
	notifySettingsChanged();
}

bool OptionsModel::GetForceIntegerScaling()
{
	return ui::Engine::Ref().GetForceIntegerScaling();
}

void OptionsModel::SetForceIntegerScaling(bool forceIntegerScaling)
{
	ui::Engine::Ref().SetForceIntegerScaling(forceIntegerScaling);
	GlobalPrefs::Ref().Set("ForceIntegerScaling", forceIntegerScaling);
	notifySettingsChanged();
}

bool OptionsModel::GetBlurryScaling()
{
	return ui::Engine::Ref().GetBlurryScaling();
}

void OptionsModel::SetBlurryScaling(bool newBlurryScaling)
{
	ui::Engine::Ref().SetBlurryScaling(newBlurryScaling);
	GlobalPrefs::Ref().Set("BlurryScaling", newBlurryScaling);
	notifySettingsChanged();
}

bool OptionsModel::GetFastQuit()
{
	return ui::Engine::Ref().GetFastQuit();
}
void OptionsModel::SetFastQuit(bool fastquit)
{
	ui::Engine::Ref().SetFastQuit(fastquit);
	GlobalPrefs::Ref().Set("FastQuit", bool(fastquit));
	notifySettingsChanged();
}

bool OptionsModel::GetGlobalQuit()
{
	return ui::Engine::Ref().GetGlobalQuit();
}
void OptionsModel::SetGlobalQuit(bool newGlobalQuit)
{
	ui::Engine::Ref().SetGlobalQuit(newGlobalQuit);
	GlobalPrefs::Ref().Set("GlobalQuit", newGlobalQuit);
	notifySettingsChanged();
}

int OptionsModel::GetDecoSpace()
{
	return gModel->GetDecoSpace();
}
void OptionsModel::SetDecoSpace(int decoSpace)
{
	GlobalPrefs::Ref().Set("Simulation.DecoSpace", decoSpace);
	gModel->SetDecoSpace(decoSpace);
	notifySettingsChanged();
}

bool OptionsModel::GetShowAvatars()
{
	return ui::Engine::Ref().ShowAvatars;
}

void OptionsModel::SetShowAvatars(bool state)
{
	ui::Engine::Ref().ShowAvatars = state;
	GlobalPrefs::Ref().Set("ShowAvatars", state);
	notifySettingsChanged();
}

bool OptionsModel::GetMouseClickRequired()
{
	return gModel->GetMouseClickRequired();
}

void OptionsModel::SetMouseClickRequired(bool mouseClickRequired)
{
	GlobalPrefs::Ref().Set("MouseClickRequired", mouseClickRequired);
	gModel->SetMouseClickRequired(mouseClickRequired);
	notifySettingsChanged();
}

bool OptionsModel::GetIncludePressure()
{
	return gModel->GetIncludePressure();
}

void OptionsModel::SetIncludePressure(bool includePressure)
{
	GlobalPrefs::Ref().Set("Simulation.IncludePressure", includePressure);
	gModel->SetIncludePressure(includePressure);
	notifySettingsChanged();
}

bool OptionsModel::GetPerfectCircle()
{
	return GlobalPrefs::Ref().Get("Brush.PerfectCircleBrush", true);
}

void OptionsModel::SetPerfectCircle(bool perfectCircle)
{
	GlobalPrefs::Ref().Set("PerfectCircleBrush", perfectCircle);
	gModel->SetPerfectCircle(perfectCircle);
	notifySettingsChanged();
}

bool OptionsModel::GetAutoSelectOppositeTool() {
	return GlobalPrefs::Ref().Get("AutoOppositeTool", true);
}

void OptionsModel::SetAutoSelectOppositeTool(bool oppositeTool) {
	GlobalPrefs::Ref().Set("AutoOppositeTool", oppositeTool);
	gModel->SetAutoSelectOppositeTool(oppositeTool);
	notifySettingsChanged();
}

bool OptionsModel::GetSecretModShortcut() {
	return GlobalPrefs::Ref().Get("SecretModShortcut", true);
}

void OptionsModel::SetSecretModShortcut(bool enabled) {
	GlobalPrefs::Ref().Set("SecretModShortcut", enabled);
	gModel->SetSecretModShortcut(enabled);
	notifySettingsChanged();
}

bool OptionsModel::GetCrosshairInBrush() {
	return GlobalPrefs::Ref().Get("Brush.CrosshairInBrush", true);
}

void OptionsModel::SetCrosshairInBrush(bool enabled) {
	GlobalPrefs::Ref().Set("Brush.CrosshairInBrush", enabled);
	gModel->SetCrosshairInBrush(enabled);
	notifySettingsChanged();
}

bool OptionsModel::GetHollowBrushes() {
	return GlobalPrefs::Ref().Get("Brush.HollowBrushes", true);
}

void OptionsModel::SetHollowBrushes(bool enabled) {
	GlobalPrefs::Ref().Set("Brush.HollowBrushes", enabled);
	gModel->SetHollowBrushes(enabled);
	notifySettingsChanged();
}

bool OptionsModel::GetAutoHideHUD() {
	return GlobalPrefs::Ref().Get("autoHideHUD", false);
}

void OptionsModel::SetAutoHideHUD(bool enabled) {
	GlobalPrefs::Ref().Set("autoHideHUD", enabled);
	gModel->SetAutoHideHUD(enabled);
	notifySettingsChanged();
}

bool OptionsModel::GetDimGlowMode() {
	return GlobalPrefs::Ref().Get("Renderer.DimGlow", false);
}

void OptionsModel::SetDimGlowMode(bool enabled) {
	GlobalPrefs::Ref().Set("Renderer.DimGlow", enabled);
	gModel->SetDimGlowMode(enabled);
	notifySettingsChanged();
}

int OptionsModel::GetDrawingFrequencyLimit() {
	auto limit = ui::Engine::Ref().GetDrawingFrequencyLimit();
	if (auto *explicitLimit = std::get_if<DrawLimitExplicit>(&limit))
		return explicitLimit->value;
	return 0;
}

void OptionsModel::SetDrawingFrequencyLimit(int limit) {
	if (limit <= 0)
		ui::Engine::Ref().SetDrawingFrequencyLimit(DrawLimitDisplay{});
	else
		ui::Engine::Ref().SetDrawingFrequencyLimit(DrawLimitExplicit{ std::min(limit, DrawLimitExplicit::maxSane) });
	GlobalPrefs::Ref().Set("Renderer.DrawFrqLimit", int(limit));
	notifySettingsChanged();
}

bool OptionsModel::GetFasterRenderer() {
	return GlobalPrefs::Ref().Get("Renderer.Fast", true);
}

void OptionsModel::SetFasterRenderer(bool enabled) {
	GlobalPrefs::Ref().Set("Renderer.Fast", enabled);
	gModel->SetFasterRenderer(enabled);
	notifySettingsChanged();
}

bool OptionsModel::GetSoundEnabled() {
	return GlobalPrefs::Ref().Get("SoundEnabled", false); //true); *ULTIMATA97*
}

void OptionsModel::SetSoundEnabled(bool enabled) {
	GlobalPrefs::Ref().Set("SoundEnabled", enabled);
	gModel->SetSoundEnabled(enabled);
}

bool OptionsModel::GetCracker1000Elements() {
	return GlobalPrefs::Ref().Get("cracker1000.elements", false);
}

void OptionsModel::SetCracker1000Elements(bool enabled) {
	GlobalPrefs::Ref().Set("cracker1000.elements", enabled);
	gModel->SetCracker1000Elements(enabled);
	notifySettingsChanged();
}

bool OptionsModel::GetCracker1000CrMenu() {
	return GlobalPrefs::Ref().Get("cracker1000.crmenu", false);
}

void OptionsModel::SetCracker1000CrMenu(bool enabled) {
	GlobalPrefs::Ref().Set("cracker1000.crmenu", enabled);
	notifySettingsChanged();
}

bool OptionsModel::GetTptmpEnabled() {
	return GlobalPrefs::Ref().Get("tptmp.enabled", true);
}

void OptionsModel::SetTptmpEnabled(bool enabled) {
	GlobalPrefs::Ref().Set("tptmp.enabled", enabled);
	notifySettingsChanged();
}

bool OptionsModel::GetTptmpAutoUpdate() {
	return GlobalPrefs::Ref().Get("tptmp.autoupdate", true);
}

void OptionsModel::SetTptmpAutoUpdate(bool enabled) {
	GlobalPrefs::Ref().Set("tptmp.autoupdate", enabled);
	notifySettingsChanged();
}

void OptionsModel::UpdateTptmpNow() {
	CommandInterface::Ref().Command("_ultimata_update_tptmp(true)");
}

bool OptionsModel::GetMomentumScroll()
{
	return ui::Engine::Ref().MomentumScroll;
}

void OptionsModel::SetMomentumScroll(bool state)
{
	GlobalPrefs::Ref().Set("MomentumScroll", state);
	ui::Engine::Ref().MomentumScroll = state;
	notifySettingsChanged();
}

bool OptionsModel::GetRedirectStd()
{
	return Client::Ref().GetRedirectStd();
}

void OptionsModel::SetRedirectStd(bool newRedirectStd)
{
	GlobalPrefs::Ref().Set("RedirectStd", newRedirectStd);
	Client::Ref().SetRedirectStd(newRedirectStd);
	notifySettingsChanged();
}
bool OptionsModel::GetAutoStartupRequest()
{
	return Client::Ref().GetAutoStartupRequest();
}

void OptionsModel::SetAutoStartupRequest(bool newAutoStartupRequest)
{
	GlobalPrefs::Ref().Set("AutoStartupRequest", newAutoStartupRequest);
	Client::Ref().SetAutoStartupRequest(newAutoStartupRequest);
	notifySettingsChanged();
}

SimFpsLimit OptionsModel::GetFpsLimit()
{
	return gModel->GetView()->GetSimFpsLimit();
}
void OptionsModel::SetFpsLimit(SimFpsLimit newFpsLimit)
{
	float saved = 2;
	if (auto *fpsLimitExplicit = std::get_if<FpsLimitExplicit>(&newFpsLimit))
	{
		saved = fpsLimitExplicit->value;
	}
	GlobalPrefs::Ref().Set("FpsLimit", saved);
	return gModel->GetView()->SetSimFpsLimit(newFpsLimit);
	notifySettingsChanged();
}

DrawLimit OptionsModel::GetDrawLimit()
{
	return ui::Engine::Ref().GetDrawingFrequencyLimit();
}
void OptionsModel::SetDrawLimit(DrawLimit newDrawLimit)
{
	int saved = 0;
	if (std::holds_alternative<DrawLimitDisplay>(newDrawLimit))
	{
		saved = -1;
	}
	if (auto *drawLimitExplicit = std::get_if<DrawLimitExplicit>(&newDrawLimit))
	{
		saved = drawLimitExplicit->value;
	}
	GlobalPrefs::Ref().Set("DrawLimit", saved);
	ui::Engine::Ref().SetDrawingFrequencyLimit(newDrawLimit);
	notifySettingsChanged();
}

void OptionsModel::notifySettingsChanged()
{
	for (size_t i = 0; i < observers.size(); i++)
	{
		observers[i]->NotifySettingsChanged(this);
	}
}

OptionsModel::~OptionsModel() {
}

