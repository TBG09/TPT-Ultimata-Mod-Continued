#pragma once
#include <functional>
#include "simulation/SimulationSettings.h"
#include "FpsLimit.h"

class GameModel;
class OptionsModel;
class ModOptionsView;
class OptionsView;
class OptionsController
{
	GameModel * gModel;
	OptionsView * view;
	ModOptionsView * mod_view;
	OptionsModel * model;
	std::function<void ()> onDone;
public:
	bool HasExited;
	OptionsController(GameModel * gModel_, bool modOptions = false, std::function<void ()> onDone = nullptr);
	void SetHeatSimulation(bool state);
	void SetAmbientHeatSimulation(bool state);
	void SetNewtonianGravity(bool state);
	void SetWaterEqualisation(bool state);
	void SetGravityMode(int gravityMode);
	void SetCustomGravityX(float x);
	void SetCustomGravityY(float y);
	void SetAirMode(int airMode);
	void SetAmbientAirTemperature(float ambientAirTemp);
	void SetEdgePressure(float edgePressure);
	void SetEdgeVelocityX(float edgeVelocityX);
	void SetEdgeVelocityY(float edgeVelocityY);
	void SetVorticityCoeff(float vorticityCoeff);
	void SetConvectionMode(int convMode);
	void SetEdgeMode(int edgeMode);
	void SetTemperatureScale(TempScale temperatureScale);
	void SetThreadedRendering(bool newThreadedRendering);
	void SetFullscreen(bool fullscreen);
	void SetChangeResolution(bool newChangeResolution);
	void SetForceIntegerScaling(bool forceIntegerScaling);
	void SetBlurryScaling(bool newBlurryScaling);
	void SetScale(int scale);
	void SetGraveExitsConsole(bool graveExitsConsole);
	void SetNativeClipoard(bool nativeClipoard);
	void SetResizable(bool resizable);
	void SetFastQuit(bool fastquit);
	void SetGlobalQuit(bool newGlobalQuit);
	void SetDecoSpace(int decoSpace);
	void SetShowAvatars(bool showAvatars);
	void SetMouseClickrequired(bool mouseClickRequired);
	void SetIncludePressure(bool includePressure);
	void SetPerfectCircle(bool perfectCircle);
	void SetOppositeToolEnabled(bool oppositeTool);
	void SetSecretModShortcut(bool enabled);
	void SetCrosshairInBrush(bool enabled);
	void SetHollowBrushes(bool enabled);
	void SetAutoHideHUD(bool enabled);
	void SetDimGlowMode(bool enabled);
	void SetDrawingFrequencyLimit(int limit);
	void SetFasterRenderer(bool enabled);
	void SetSoundEnabled(bool enabled);
	void SetCracker1000Elements(bool enabled);
	void SetCracker1000CrMenu(bool enabled);
	void SetTptmpEnabled(bool enabled);
	void SetTptmpAutoUpdate(bool enabled);
	void UpdateTptmpNow();

	void SetMomentumScroll(bool momentumScroll);
	void SetRedirectStd(bool newRedirectStd);
	void SetAutoStartupRequest(bool newAutoStartupRequest);
	void SetFpsLimit(SimFpsLimit newFpsLimit);
	void SetDrawLimit(DrawLimit newDrawLimit);
	
	void Exit();
	OptionsView * GetView();
	virtual ~OptionsController();
};
