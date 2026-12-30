#include "OptionsController.h"

#include "ModOptionsView.h"
#include "OptionsView.h"
#include "OptionsModel.h"

#include "Controller.h"

OptionsController::OptionsController(GameModel * gModel_, bool modOption, std::function<void ()> onDone_):
	gModel(gModel_),
	onDone(onDone_),
	HasExited(false)
{
	view = modOption ?
		reinterpret_cast<OptionsView*>(new ModOptionsView()) :
		reinterpret_cast<OptionsView*>(new VanillaOptionsView());
	model = new OptionsModel(gModel);
	model->AddObserver(view);

	view->AttachController(this);
}

void OptionsController::SetHeatSimulation(bool state)
{
	model->SetHeatSimulation(state);
}

void OptionsController::SetAmbientHeatSimulation(bool state)
{
	model->SetAmbientHeatSimulation(state);
}

void OptionsController::SetNewtonianGravity(bool state)
{
	model->SetNewtonianGravity(state);
}

void OptionsController::SetWaterEqualisation(bool state)
{
	model->SetWaterEqualisation(state);
}

void OptionsController::SetGravityMode(int gravityMode)
{
	model->SetGravityMode(gravityMode);
}

void OptionsController::SetCustomGravityX(float x)
{
	model->SetCustomGravityX(x);
}

void OptionsController::SetCustomGravityY(float y)
{
	model->SetCustomGravityY(y);
}

void OptionsController::SetAirMode(int airMode)
{
	model->SetAirMode(airMode);
}

void OptionsController::SetAmbientAirTemperature(float ambientAirTemp)
{
	model->SetAmbientAirTemperature(ambientAirTemp);
}

void OptionsController::SetEdgePressure(float edgePressure)
{
	model->SetEdgePressure(edgePressure);
}

void OptionsController::SetEdgeVelocityX(float edgeVelocityX)
{
	model->SetEdgeVelocityX(edgeVelocityX);
}

void OptionsController::SetEdgeVelocityY(float edgeVelocityY)
{
	model->SetEdgeVelocityY(edgeVelocityY);
}

void OptionsController::SetVorticityCoeff(float vorticityCoeff)
{
	model->SetVorticityCoeff(vorticityCoeff);
}

void OptionsController::SetConvectionMode(int convMode)
{
	model->SetConvectionMode(convMode);
}

void OptionsController::SetEdgeMode(int edgeMode)
{
	model->SetEdgeMode(edgeMode);
}

void OptionsController::SetTemperatureScale(TempScale temperatureScale)
{
	model->SetTemperatureScale(temperatureScale);
}

void OptionsController::SetThreadedRendering(bool newThreadedRendering)
{
	model->SetThreadedRendering(newThreadedRendering);
}

void OptionsController::SetFullscreen(bool fullscreen)
{
	model->SetFullscreen(fullscreen);
}

void OptionsController::SetChangeResolution(bool newChangeResolution)
{
	model->SetChangeResolution(newChangeResolution);
}

void OptionsController::SetForceIntegerScaling(bool forceIntegerScaling)
{
	model->SetForceIntegerScaling(forceIntegerScaling);
}

void OptionsController::SetBlurryScaling(bool newBlurryScaling)
{
	model->SetBlurryScaling(newBlurryScaling);
}

void OptionsController::SetShowAvatars(bool showAvatars)
{
	model->SetShowAvatars(showAvatars);
}

void OptionsController::SetScale(int scale)
{
	model->SetScale(scale);
}

void OptionsController::SetGraveExitsConsole(bool graveExitsConsole)
{
	model->SetGraveExitsConsole(graveExitsConsole);
}

void OptionsController::SetNativeClipoard(bool nativeClipoard)
{
	model->SetNativeClipoard(nativeClipoard);
}

void OptionsController::SetResizable(bool resizable)
{
	model->SetResizable(resizable);
}

void OptionsController::SetFastQuit(bool fastquit)
{
	model->SetFastQuit(fastquit);
}

void OptionsController::SetGlobalQuit(bool newGlobalQuit)
{
	model->SetGlobalQuit(newGlobalQuit);
}

void OptionsController::SetDecoSpace(int decoSpace)
{
	model->SetDecoSpace(decoSpace);
}

OptionsView * OptionsController::GetView()
{
	return view;
}

void OptionsController::SetMouseClickrequired(bool mouseClickRequired)
{
	model->SetMouseClickRequired(mouseClickRequired);
}

void OptionsController::SetIncludePressure(bool includePressure)
{
	model->SetIncludePressure(includePressure);
}

void OptionsController::SetPerfectCircle(bool perfectCircle)
{
	model->SetPerfectCircle(perfectCircle);
}

void OptionsController::SetOppositeToolEnabled(bool oppositeTool) {
	model->SetAutoSelectOppositeTool(oppositeTool);
}
void OptionsController::SetSecretModShortcut(bool enabled) {
	model->SetSecretModShortcut(enabled);
}
void OptionsController::SetCrosshairInBrush(bool enabled) {
	model->SetCrosshairInBrush(enabled);
}
void OptionsController::SetHollowBrushes(bool enabled) {
	model->SetHollowBrushes(enabled);
}
void OptionsController::SetAutoHideHUD(bool enabled) {
	model->SetAutoHideHUD(enabled);
}
void OptionsController::SetDimGlowMode(bool enabled) {
	model->SetDimGlowMode(enabled);
}
void OptionsController::SetDrawingFrequencyLimit(int limit) {
	model->SetDrawingFrequencyLimit(limit);
}
void OptionsController::SetFasterRenderer(bool enabled) {
	model->SetFasterRenderer(enabled);
}
void OptionsController::SetSoundEnabled(bool enabled) {
	model->SetSoundEnabled(enabled);
}
void OptionsController::SetCracker1000Elements(bool enabled) {
	model->SetCracker1000Elements(enabled);
}
void OptionsController::SetCracker1000CrMenu(bool enabled) {
	model->SetCracker1000CrMenu(enabled);
}
void OptionsController::SetTptmpEnabled(bool enabled) {
	model->SetTptmpEnabled(enabled);
}
void OptionsController::SetTptmpAutoUpdate(bool enabled) {
	model->SetTptmpAutoUpdate(enabled);
}
void OptionsController::UpdateTptmpNow() {
	model->UpdateTptmpNow();
}

void OptionsController::SetMomentumScroll(bool momentumScroll)
{
	model->SetMomentumScroll(momentumScroll);
}

void OptionsController::SetRedirectStd(bool newRedirectStd)
{
	model->SetRedirectStd(newRedirectStd);
}

void OptionsController::SetAutoStartupRequest(bool newAutoStartupRequest)
{
	model->SetAutoStartupRequest(newAutoStartupRequest);
}

void OptionsController::SetFpsLimit(SimFpsLimit newFpsLimit)
{
	model->SetFpsLimit(newFpsLimit);
}

void OptionsController::SetDrawLimit(DrawLimit newDrawLimit)
{
	model->SetDrawLimit(newDrawLimit);
}

void OptionsController::Exit()
{
	view->CloseActiveWindow();

	if (onDone)
		onDone();
	HasExited = true;
}


OptionsController::~OptionsController()
{
	delete model;
	view->CloseActiveWindow();
	delete view;
}

