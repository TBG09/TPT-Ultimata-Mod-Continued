#pragma once
#include "gui/interface/Colour.h"
#include "common/String.h"

struct ThemeColors
{
	ui::Colour InformationTitle = ui::Colour(140, 140, 255);
	ui::Colour WarningTitle = ui::Colour(255, 216, 32);
	ui::Colour ErrorTitle = ui::Colour(255, 64, 32);
	ui::Colour ConfirmButton = ui::Colour(255, 255, 50);

	ui::Colour ActiveBorder = ui::Colour(255, 255, 255);
	ui::Colour InactiveBorder = ui::Colour(70, 70, 70);
	ui::Colour ActiveBackground = ui::Colour(50, 50, 50);
	ui::Colour InactiveBackground = ui::Colour(0, 0, 0);

	ui::Colour WidgetBorderInactive = ui::Colour(70, 70, 70);
	ui::Colour WidgetBorderHover = ui::Colour(255, 255, 255);
	ui::Colour WidgetBorderActive = ui::Colour(235, 235, 235);
	ui::Colour WidgetBorderFavorite = ui::Colour(255, 255, 0);

	ui::Colour WidgetBgInactive = ui::Colour(0, 0, 0);
	ui::Colour WidgetBgHover = ui::Colour(20, 20, 20);
	ui::Colour WidgetText = ui::Colour(255, 255, 255);

	ui::Colour Cracker1000Outline = ui::Colour(131, 0, 255);
	ui::Colour SelectedLeft = ui::Colour(255, 0, 0);
	ui::Colour SelectedRight = ui::Colour(0, 0, 255);
	ui::Colour SelectedMiddle = ui::Colour(0, 255, 0);
	ui::Colour SaveOutline = ui::Colour(180, 180, 180);
	ui::Colour CrMenuBackground = ui::Colour(0, 0, 0);
};

class ThemeManager
{
public:
	enum Preset
	{
		PresetDefault = 0,
		PresetCrackerPurple,
		PresetMidnightBlue,
		PresetMatrixGreen,
		PresetCrimson,
		PresetAmber,
		PresetCustom
	};

	static ThemeColors &Current();
	static Preset GetPreset();
	static void SetPreset(Preset preset);
	static ThemeColors GetPresetColors(Preset preset);
	static void ResetToDefault();

	static void Apply();
	static void LoadFromPrefs();
	static void SaveToPrefs();

	static ByteString PresetToName(Preset preset);
	static Preset NameToPreset(const ByteString &name);
	static ByteString ColourToHex(ui::Colour colour);
	static bool HexToColour(const ByteString &hex, ui::Colour &out);
};
