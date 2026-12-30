#pragma once
#include "gui/interface/Window.h"
#include "gui/interface/Colour.h"
#include <vector>

namespace ui
{
	class DropDown;
	class Textbox;
	class Label;
	class ScrollPanel;
}

class ColorSwatch;

class UISettingsView : public ui::Window
{
	ui::Label *titleLabel;
	ui::DropDown *presetDropDown;
	ui::DropDown *touchPaddingDropDown;
	ui::ScrollPanel *scrollPanel;

	struct ColorRow
	{
		ui::Textbox *textbox;
		ColorSwatch *swatch;
	};
	std::vector<ColorRow> rows;
	bool updatingFields = false;

	void RefreshFieldsFromTheme();
	void OnColorEdited(int index);

public:
	UISettingsView();
	void OnDraw() override;
	virtual ~UISettingsView() = default;
};
