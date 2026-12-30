#include "UISettingsView.h"
#include "ThemeManager.h"
#include "prefs/GlobalPrefs.h"
#include "gui/Style.h"
#include "gui/interface/Button.h"
#include "gui/interface/DropDown.h"
#include "gui/interface/Label.h"
#include "gui/interface/ScrollPanel.h"
#include "gui/interface/Textbox.h"
#include "graphics/Graphics.h"
#include <algorithm>

class ColorSwatch : public ui::Component
{
	ui::Colour colour;
public:
	ColorSwatch(ui::Point position, ui::Point size, ui::Colour initialColour)
		: ui::Component(position, size), colour(initialColour)
	{}

	void SetColour(ui::Colour c)
	{
		colour = c;
	}

	void Draw(const ui::Point &screenPos) override
	{
		Graphics *g = GetGraphics();
		g->BlendFilledRect(RectSized(screenPos, Size), colour);
		g->BlendRect(RectSized(screenPos, Size), RGBA(255, 255, 255, 180));
	}
};

static ui::Colour *GetThemeField(ThemeColors &c, int index)
{
	switch (index)
	{
	case 0:  return &c.InformationTitle;
	case 1:  return &c.WarningTitle;
	case 2:  return &c.ErrorTitle;
	case 3:  return &c.ConfirmButton;
	case 4:  return &c.ActiveBorder;
	case 5:  return &c.InactiveBorder;
	case 6:  return &c.ActiveBackground;
	case 7:  return &c.InactiveBackground;
	case 8:  return &c.WidgetBorderInactive;
	case 9:  return &c.WidgetBorderHover;
	case 10: return &c.WidgetBorderActive;
	case 11: return &c.WidgetBorderFavorite;
	case 12: return &c.WidgetBgInactive;
	case 13: return &c.WidgetBgHover;
	case 14: return &c.WidgetText;
	case 15: return &c.Cracker1000Outline;
	case 16: return &c.SelectedLeft;
	case 17: return &c.SelectedRight;
	case 18: return &c.SelectedMiddle;
	case 19: return &c.SaveOutline;
	case 20: return &c.CrMenuBackground;
	default: return &c.InformationTitle;
	}
}

UISettingsView::UISettingsView()
	: ui::Window(ui::Point(-1, -1), ui::Point(320, 280))
{
	titleLabel = new ui::Label(ui::Point(4, 3), ui::Point(Size.X - 8, 18), "UI Settings / Theme");
	titleLabel->SetTextColour(style::Colour::InformationTitle);
	titleLabel->Appearance.HorizontalAlign = ui::Appearance::AlignLeft;
	titleLabel->Appearance.VerticalAlign = ui::Appearance::AlignMiddle;
	AddComponent(titleLabel);

	auto *presetLabel = new ui::Label(ui::Point(8, 26), ui::Point(100, 16), "Theme Preset:");
	presetLabel->Appearance.HorizontalAlign = ui::Appearance::AlignLeft;
	presetLabel->Appearance.VerticalAlign = ui::Appearance::AlignMiddle;
	AddComponent(presetLabel);

	presetDropDown = new ui::DropDown(ui::Point(116, 26), ui::Point(Size.X - 124, 16));
	presetDropDown->AddOption({ "Default", ThemeManager::PresetDefault });
	presetDropDown->AddOption({ "Cracker Purple", ThemeManager::PresetCrackerPurple });
	presetDropDown->AddOption({ "Midnight Blue", ThemeManager::PresetMidnightBlue });
	presetDropDown->AddOption({ "Matrix Green", ThemeManager::PresetMatrixGreen });
	presetDropDown->AddOption({ "Crimson", ThemeManager::PresetCrimson });
	presetDropDown->AddOption({ "Amber", ThemeManager::PresetAmber });
	presetDropDown->AddOption({ "Custom", ThemeManager::PresetCustom });
	presetDropDown->SetOption(ThemeManager::GetPreset());
	presetDropDown->SetActionCallback({ [this] {
		auto preset = static_cast<ThemeManager::Preset>(presetDropDown->GetOption().second);
		ThemeManager::SetPreset(preset);
		ThemeManager::Apply();
		ThemeManager::SaveToPrefs();
		RefreshFieldsFromTheme();
	} });
	AddComponent(presetDropDown);

	auto *padLabel = new ui::Label(ui::Point(8, 46), ui::Point(100, 16), "Touch Padding:");
	padLabel->Appearance.HorizontalAlign = ui::Appearance::AlignLeft;
	padLabel->Appearance.VerticalAlign = ui::Appearance::AlignMiddle;
	AddComponent(padLabel);

	touchPaddingDropDown = new ui::DropDown(ui::Point(116, 46), ui::Point(Size.X - 124, 16));
	touchPaddingDropDown->AddOption({ "Off (0px)", 0 });
	touchPaddingDropDown->AddOption({ "Small (+2px)", 2 });
	touchPaddingDropDown->AddOption({ "Medium (+4px)", 4 });
	touchPaddingDropDown->AddOption({ "Large (+6px)", 6 });
	touchPaddingDropDown->SetOption(ui::Window::TouchHitboxPadding);
	touchPaddingDropDown->SetActionCallback({ [this] {
		int pad = touchPaddingDropDown->GetOption().second;
		ui::Window::TouchHitboxPadding = pad;
		GlobalPrefs::Ref().Set("UI.TouchPadding", pad);
	} });
	AddComponent(touchPaddingDropDown);

	scrollPanel = new ui::ScrollPanel(ui::Point(1, 68), ui::Point(Size.X - 2, Size.Y - 86));
	AddComponent(scrollPanel);

	const String labels[21] = {
		"Info Title",
		"Warning Title",
		"Error Title",
		"Confirm Button",
		"Window Border",
		"Inactive Border",
		"Active BG",
		"Window BG",
		"Widget Border",
		"Widget Hover Border",
		"Widget Active Border",
		"Favorite Star",
		"Widget BG",
		"Widget Hover BG",
		"Widget Text",
		"Cracker1000 Outline",
		"Selected (Left)",
		"Selected (Right)",
		"Selected (Middle)",
		"Save Outline",
		"Lua / Cr-Menu BG",
	};

	int y = 4;
	for (int i = 0; i < 21; ++i)
	{
		auto *lbl = new ui::Label(ui::Point(8, y), ui::Point(132, 16), labels[i]);
		lbl->Appearance.HorizontalAlign = ui::Appearance::AlignLeft;
		lbl->Appearance.VerticalAlign = ui::Appearance::AlignMiddle;
		scrollPanel->AddChild(lbl);

		auto *tb = new ui::Textbox(ui::Point(144, y), ui::Point(80, 16), "", "RRGGBB");
		tb->SetLimit(6);
		tb->Appearance.HorizontalAlign = ui::Appearance::AlignLeft;
		tb->SetActionCallback({ [this, i] {
			if (!updatingFields)
			{
				OnColorEdited(i);
			}
		} });
		scrollPanel->AddChild(tb);

		auto *swatch = new ColorSwatch(ui::Point(232, y), ui::Point(28, 16), ui::Colour(0, 0, 0));
		scrollPanel->AddChild(swatch);

		rows.push_back({ tb, swatch });
		y += 22;
	}
	scrollPanel->InnerSize = ui::Point(Size.X - 2, y + 6);

	auto *resetButton = new ui::Button(ui::Point(0, Size.Y - 16), ui::Point(Size.X / 2, 16), "Reset to Default");
	resetButton->SetActionCallback({ [this] {
		ThemeManager::ResetToDefault();
		presetDropDown->SetOption(ThemeManager::PresetDefault);
		RefreshFieldsFromTheme();
	} });
	AddComponent(resetButton);

	auto *okButton = new ui::Button(ui::Point(Size.X / 2, Size.Y - 16), ui::Point(Size.X - Size.X / 2, 16), "OK");
	okButton->SetActionCallback({ [this] {
		CloseActiveWindow();
		SelfDestruct();
	} });
	AddComponent(okButton);
	SetOkayButton(okButton);
	SetCancelButton(okButton);

	RefreshFieldsFromTheme();
}

void UISettingsView::OnDraw()
{
	Graphics *g = GetGraphics();
	g->DrawFilledRect(RectSized(Position, Size), style::Colour::InactiveBackground.NoAlpha());
	g->DrawRect(RectSized(Position, Size), style::Colour::ActiveBorder.NoAlpha());
	g->DrawLine({ Position.X, Position.Y + 22 }, { Position.X + Size.X - 1, Position.Y + 22 }, style::Colour::InactiveBorder.NoAlpha());
}

void UISettingsView::RefreshFieldsFromTheme()
{
	updatingFields = true;
	auto &c = ThemeManager::Current();
	for (int i = 0; i < 21; ++i)
	{
		ui::Colour col = *GetThemeField(c, i);
		rows[i].textbox->SetText(ThemeManager::ColourToHex(col).FromUtf8());
		rows[i].swatch->SetColour(col);
	}
	titleLabel->SetTextColour(c.InformationTitle);
	updatingFields = false;
}

void UISettingsView::OnColorEdited(int index)
{
	ByteString hex = rows[index].textbox->GetText().ToUtf8();
	ui::Colour parsed;
	if (!ThemeManager::HexToColour(hex, parsed))
	{
		return;
	}

	auto &c = ThemeManager::Current();
	*GetThemeField(c, index) = parsed;
	rows[index].swatch->SetColour(parsed);
	if (index == 0)
	{
		titleLabel->SetTextColour(parsed);
	}

	ThemeManager::SetPreset(ThemeManager::PresetCustom);
	updatingFields = true;
	presetDropDown->SetOption(ThemeManager::PresetCustom);
	updatingFields = false;

	ThemeManager::Apply();
	ThemeManager::SaveToPrefs();
}
