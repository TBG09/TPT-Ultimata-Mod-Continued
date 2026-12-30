#include "ThemeManager.h"
#include "gui/Style.h"
#include "gui/interface/Appearance.h"
#include "gui/interface/Window.h"
#include "prefs/GlobalPrefs.h"
#include <cstdio>
#include <cctype>

namespace
{
	ThemeColors currentColors;
	ThemeManager::Preset currentPreset = ThemeManager::PresetDefault;

	ui::Colour FromRGB(int r, int g, int b)
	{
		return ui::Colour(r, g, b, 255);
	}
}

ThemeColors &ThemeManager::Current()
{
	return currentColors;
}

ThemeManager::Preset ThemeManager::GetPreset()
{
	return currentPreset;
}

ThemeColors ThemeManager::GetPresetColors(Preset preset)
{
	ThemeColors c;
	switch (preset)
	{
	case PresetCrackerPurple:
		c.InformationTitle = FromRGB(0x83, 0x00, 0xFF);
		c.WarningTitle = FromRGB(0xFF, 0xC8, 0x32);
		c.ErrorTitle = FromRGB(0xFF, 0x40, 0x60);
		c.ConfirmButton = FromRGB(0xB4, 0x66, 0xFF);
		c.ActiveBorder = FromRGB(0x83, 0x00, 0xFF);
		c.InactiveBorder = FromRGB(0x4A, 0x20, 0x7A);
		c.ActiveBackground = FromRGB(0x28, 0x10, 0x42);
		c.InactiveBackground = FromRGB(0x0B, 0x06, 0x12);
		c.WidgetBorderInactive = FromRGB(0x4A, 0x20, 0x7A);
		c.WidgetBorderHover = FromRGB(0x83, 0x00, 0xFF);
		c.WidgetBorderActive = FromRGB(0xB4, 0x66, 0xFF);
		c.WidgetBorderFavorite = FromRGB(0xD5, 0x80, 0xFF);
		c.WidgetBgInactive = FromRGB(0x0B, 0x06, 0x12);
		c.WidgetBgHover = FromRGB(0x1E, 0x0D, 0x33);
		c.WidgetText = FromRGB(0xF0, 0xE6, 0xFF);
		break;

	case PresetMidnightBlue:
		c.InformationTitle = FromRGB(0x4D, 0xA6, 0xFF);
		c.WarningTitle = FromRGB(0xFF, 0xD1, 0x66);
		c.ErrorTitle = FromRGB(0xFF, 0x5C, 0x5C);
		c.ConfirmButton = FromRGB(0x66, 0xCC, 0xFF);
		c.ActiveBorder = FromRGB(0x4D, 0xA6, 0xFF);
		c.InactiveBorder = FromRGB(0x24, 0x3B, 0x5E);
		c.ActiveBackground = FromRGB(0x16, 0x26, 0x40);
		c.InactiveBackground = FromRGB(0x07, 0x0D, 0x18);
		c.WidgetBorderInactive = FromRGB(0x24, 0x3B, 0x5E);
		c.WidgetBorderHover = FromRGB(0x4D, 0xA6, 0xFF);
		c.WidgetBorderActive = FromRGB(0x80, 0xC4, 0xFF);
		c.WidgetBorderFavorite = FromRGB(0x00, 0xE5, 0xFF);
		c.WidgetBgInactive = FromRGB(0x07, 0x0D, 0x18);
		c.WidgetBgHover = FromRGB(0x12, 0x20, 0x36);
		c.WidgetText = FromRGB(0xE0, 0xEE, 0xFF);
		break;

	case PresetMatrixGreen:
		c.InformationTitle = FromRGB(0x00, 0xFF, 0x41);
		c.WarningTitle = FromRGB(0xCC, 0xFF, 0x00);
		c.ErrorTitle = FromRGB(0xFF, 0x33, 0x33);
		c.ConfirmButton = FromRGB(0x33, 0xFF, 0x66);
		c.ActiveBorder = FromRGB(0x00, 0xFF, 0x41);
		c.InactiveBorder = FromRGB(0x14, 0x5A, 0x24);
		c.ActiveBackground = FromRGB(0x0C, 0x2A, 0x12);
		c.InactiveBackground = FromRGB(0x02, 0x0A, 0x04);
		c.WidgetBorderInactive = FromRGB(0x14, 0x5A, 0x24);
		c.WidgetBorderHover = FromRGB(0x00, 0xFF, 0x41);
		c.WidgetBorderActive = FromRGB(0x66, 0xFF, 0x88);
		c.WidgetBorderFavorite = FromRGB(0xAA, 0xFF, 0x00);
		c.WidgetBgInactive = FromRGB(0x02, 0x0A, 0x04);
		c.WidgetBgHover = FromRGB(0x0A, 0x22, 0x0F);
		c.WidgetText = FromRGB(0xCC, 0xFF, 0xD4);
		break;

	case PresetCrimson:
		c.InformationTitle = FromRGB(0xFF, 0x2A, 0x4B);
		c.WarningTitle = FromRGB(0xFF, 0xB8, 0x30);
		c.ErrorTitle = FromRGB(0xFF, 0x1A, 0x1A);
		c.ConfirmButton = FromRGB(0xFF, 0x66, 0x7A);
		c.ActiveBorder = FromRGB(0xFF, 0x2A, 0x4B);
		c.InactiveBorder = FromRGB(0x66, 0x1A, 0x26);
		c.ActiveBackground = FromRGB(0x33, 0x0E, 0x14);
		c.InactiveBackground = FromRGB(0x10, 0x05, 0x07);
		c.WidgetBorderInactive = FromRGB(0x66, 0x1A, 0x26);
		c.WidgetBorderHover = FromRGB(0xFF, 0x2A, 0x4B);
		c.WidgetBorderActive = FromRGB(0xFF, 0x66, 0x7A);
		c.WidgetBorderFavorite = FromRGB(0xFF, 0xAA, 0x33);
		c.WidgetBgInactive = FromRGB(0x10, 0x05, 0x07);
		c.WidgetBgHover = FromRGB(0x28, 0x0B, 0x10);
		c.WidgetText = FromRGB(0xFF, 0xE8, 0xEC);
		break;

	case PresetAmber:
		c.InformationTitle = FromRGB(0xFF, 0xB0, 0x00);
		c.WarningTitle = FromRGB(0xFF, 0xD8, 0x32);
		c.ErrorTitle = FromRGB(0xFF, 0x44, 0x22);
		c.ConfirmButton = FromRGB(0xFF, 0xCC, 0x44);
		c.ActiveBorder = FromRGB(0xFF, 0xB0, 0x00);
		c.InactiveBorder = FromRGB(0x66, 0x44, 0x0A);
		c.ActiveBackground = FromRGB(0x33, 0x22, 0x05);
		c.InactiveBackground = FromRGB(0x0E, 0x0A, 0x02);
		c.WidgetBorderInactive = FromRGB(0x66, 0x44, 0x0A);
		c.WidgetBorderHover = FromRGB(0xFF, 0xB0, 0x00);
		c.WidgetBorderActive = FromRGB(0xFF, 0xCC, 0x44);
		c.WidgetBorderFavorite = FromRGB(0xFF, 0xE0, 0x66);
		c.WidgetBgInactive = FromRGB(0x0E, 0x0A, 0x02);
		c.WidgetBgHover = FromRGB(0x26, 0x19, 0x04);
		c.WidgetText = FromRGB(0xFF, 0xF3, 0xD6);
		break;

	case PresetDefault:
	case PresetCustom:
	default:
		break;
	}
	return c;
}

void ThemeManager::SetPreset(Preset preset)
{
	currentPreset = preset;
	if (preset != PresetCustom)
	{
		currentColors = GetPresetColors(preset);
	}
}

void ThemeManager::ResetToDefault()
{
	SetPreset(PresetDefault);
	Apply();
	SaveToPrefs();
}

void ThemeManager::Apply()
{
	style::Colour::InformationTitle = currentColors.InformationTitle;
	style::Colour::WarningTitle = currentColors.WarningTitle;
	style::Colour::ErrorTitle = currentColors.ErrorTitle;
	style::Colour::ConfirmButton = currentColors.ConfirmButton;
	style::Colour::ActiveBorder = currentColors.ActiveBorder;
	style::Colour::InactiveBorder = currentColors.InactiveBorder;
	style::Colour::ActiveBackground = currentColors.ActiveBackground;
	style::Colour::InactiveBackground = currentColors.InactiveBackground;

	ui::Appearance::DefaultBorderInactive = currentColors.WidgetBorderInactive;
	ui::Appearance::DefaultBorderHover = currentColors.WidgetBorderHover;
	ui::Appearance::DefaultBorderActive = currentColors.WidgetBorderActive;
	ui::Appearance::DefaultBorderFavorite = currentColors.WidgetBorderFavorite;
	ui::Appearance::DefaultBackgroundInactive = currentColors.WidgetBgInactive;
	ui::Appearance::DefaultBackgroundHover = currentColors.WidgetBgHover;
	ui::Appearance::DefaultTextInactive = currentColors.WidgetText;
	ui::Appearance::DefaultTextHover = currentColors.WidgetText;
}

ByteString ThemeManager::PresetToName(Preset preset)
{
	switch (preset)
	{
	case PresetCrackerPurple: return "Cracker Purple";
	case PresetMidnightBlue: return "Midnight Blue";
	case PresetMatrixGreen: return "Matrix Green";
	case PresetCrimson: return "Crimson";
	case PresetAmber: return "Amber";
	case PresetCustom: return "Custom";
	case PresetDefault:
	default:
		return "Default";
	}
}

ThemeManager::Preset ThemeManager::NameToPreset(const ByteString &name)
{
	if (name == "Cracker Purple") return PresetCrackerPurple;
	if (name == "Midnight Blue") return PresetMidnightBlue;
	if (name == "Matrix Green") return PresetMatrixGreen;
	if (name == "Crimson") return PresetCrimson;
	if (name == "Amber") return PresetAmber;
	if (name == "Custom") return PresetCustom;
	return PresetDefault;
}

ByteString ThemeManager::ColourToHex(ui::Colour colour)
{
	char buf[16];
	std::snprintf(buf, sizeof(buf), "%02X%02X%02X", int(colour.Red), int(colour.Green), int(colour.Blue));
	return ByteString(buf);
}

bool ThemeManager::HexToColour(const ByteString &hex, ui::Colour &out)
{
	ByteString s = hex;
	if (!s.empty() && s[0] == '#')
	{
		s = s.substr(1);
	}
	if (s.size() != 6)
	{
		return false;
	}
	unsigned int val = 0;
	for (char ch : s)
	{
		if (!std::isxdigit(static_cast<unsigned char>(ch)))
		{
			return false;
		}
		val <<= 4;
		if (ch >= '0' && ch <= '9') val |= (ch - '0');
		else if (ch >= 'a' && ch <= 'f') val |= (ch - 'a' + 10);
		else if (ch >= 'A' && ch <= 'F') val |= (ch - 'A' + 10);
	}
	out = ui::Colour((val >> 16) & 0xFF, (val >> 8) & 0xFF, val & 0xFF, 255);
	return true;
}

void ThemeManager::LoadFromPrefs()
{
	auto &prefs = GlobalPrefs::Ref();
	ui::Window::TouchHitboxPadding = prefs.Get("UI.TouchPadding", 0);
	currentPreset = NameToPreset(prefs.Get("Theme.Preset", ByteString("Default")));
	currentColors = GetPresetColors(currentPreset == PresetCustom ? PresetDefault : currentPreset);

	auto loadColor = [&prefs](const char *key, ui::Colour &target) {
		ByteString hex = prefs.Get(key, ColourToHex(target));
		ui::Colour parsed;
		if (HexToColour(hex, parsed))
		{
			target = parsed;
		}
	};

	if (currentPreset == PresetCustom)
	{
		loadColor("Theme.InformationTitle", currentColors.InformationTitle);
		loadColor("Theme.WarningTitle", currentColors.WarningTitle);
		loadColor("Theme.ErrorTitle", currentColors.ErrorTitle);
		loadColor("Theme.ConfirmButton", currentColors.ConfirmButton);
		loadColor("Theme.ActiveBorder", currentColors.ActiveBorder);
		loadColor("Theme.InactiveBorder", currentColors.InactiveBorder);
		loadColor("Theme.ActiveBackground", currentColors.ActiveBackground);
		loadColor("Theme.InactiveBackground", currentColors.InactiveBackground);
		loadColor("Theme.WidgetBorderInactive", currentColors.WidgetBorderInactive);
		loadColor("Theme.WidgetBorderHover", currentColors.WidgetBorderHover);
		loadColor("Theme.WidgetBorderActive", currentColors.WidgetBorderActive);
		loadColor("Theme.WidgetBorderFavorite", currentColors.WidgetBorderFavorite);
		loadColor("Theme.WidgetBgInactive", currentColors.WidgetBgInactive);
		loadColor("Theme.WidgetBgHover", currentColors.WidgetBgHover);
		loadColor("Theme.WidgetText", currentColors.WidgetText);
		loadColor("Theme.Cracker1000Outline", currentColors.Cracker1000Outline);
		loadColor("Theme.SelectedLeft", currentColors.SelectedLeft);
		loadColor("Theme.SelectedRight", currentColors.SelectedRight);
		loadColor("Theme.SelectedMiddle", currentColors.SelectedMiddle);
		loadColor("Theme.SaveOutline", currentColors.SaveOutline);
		loadColor("Theme.CrMenuBackground", currentColors.CrMenuBackground);
	}

	Apply();
}

void ThemeManager::SaveToPrefs()
{
	auto &prefs = GlobalPrefs::Ref();
	ui::Window::TouchHitboxPadding = prefs.Get("UI.TouchPadding", 0);
	prefs.Set("Theme.Preset", PresetToName(currentPreset));
	prefs.Set("Theme.InformationTitle", ColourToHex(currentColors.InformationTitle));
	prefs.Set("Theme.WarningTitle", ColourToHex(currentColors.WarningTitle));
	prefs.Set("Theme.ErrorTitle", ColourToHex(currentColors.ErrorTitle));
	prefs.Set("Theme.ConfirmButton", ColourToHex(currentColors.ConfirmButton));
	prefs.Set("Theme.ActiveBorder", ColourToHex(currentColors.ActiveBorder));
	prefs.Set("Theme.InactiveBorder", ColourToHex(currentColors.InactiveBorder));
	prefs.Set("Theme.ActiveBackground", ColourToHex(currentColors.ActiveBackground));
	prefs.Set("Theme.InactiveBackground", ColourToHex(currentColors.InactiveBackground));
	prefs.Set("Theme.WidgetBorderInactive", ColourToHex(currentColors.WidgetBorderInactive));
	prefs.Set("Theme.WidgetBorderHover", ColourToHex(currentColors.WidgetBorderHover));
	prefs.Set("Theme.WidgetBorderActive", ColourToHex(currentColors.WidgetBorderActive));
	prefs.Set("Theme.WidgetBorderFavorite", ColourToHex(currentColors.WidgetBorderFavorite));
	prefs.Set("Theme.WidgetBgInactive", ColourToHex(currentColors.WidgetBgInactive));
	prefs.Set("Theme.WidgetBgHover", ColourToHex(currentColors.WidgetBgHover));
	prefs.Set("Theme.WidgetText", ColourToHex(currentColors.WidgetText));
	prefs.Set("Theme.Cracker1000Outline", ColourToHex(currentColors.Cracker1000Outline));
	prefs.Set("Theme.SelectedLeft", ColourToHex(currentColors.SelectedLeft));
	prefs.Set("Theme.SelectedRight", ColourToHex(currentColors.SelectedRight));
	prefs.Set("Theme.SelectedMiddle", ColourToHex(currentColors.SelectedMiddle));
	prefs.Set("Theme.SaveOutline", ColourToHex(currentColors.SaveOutline));
	prefs.Set("Theme.CrMenuBackground", ColourToHex(currentColors.CrMenuBackground));
}
