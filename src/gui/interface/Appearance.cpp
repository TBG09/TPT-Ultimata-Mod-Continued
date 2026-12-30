#include "Appearance.h"
#include "graphics/Graphics.h"
#include "graphics/VideoBuffer.h"
#include <iostream>

namespace ui
{
	ui::Colour Appearance::DefaultBackgroundHover = 0x141414_rgb .WithAlpha(0xFF);
	ui::Colour Appearance::DefaultBackgroundInactive = 0x000000_rgb .WithAlpha(0xFF);
	ui::Colour Appearance::DefaultBackgroundActive = 0xFFFFFF_rgb .WithAlpha(0xFF);
	ui::Colour Appearance::DefaultBackgroundDisabled = 0x0A0A0A_rgb .WithAlpha(0xFF);

	ui::Colour Appearance::DefaultTextHover = 0xFFFFFF_rgb .WithAlpha(0xFF);
	ui::Colour Appearance::DefaultTextInactive = 0xFFFFFF_rgb .WithAlpha(0xFF);
	ui::Colour Appearance::DefaultTextActive = 0x000000_rgb .WithAlpha(0xFF);
	ui::Colour Appearance::DefaultTextDisabled = 0x646464_rgb .WithAlpha(0xFF);

	ui::Colour Appearance::DefaultBorderHover = 0xFFFFFF_rgb .WithAlpha(0xFF);
	ui::Colour Appearance::DefaultBorderInactive = 0x464646_rgb .WithAlpha(0xFF);
	ui::Colour Appearance::DefaultBorderActive = 0xEBEBEB_rgb .WithAlpha(0xFF);
	ui::Colour Appearance::DefaultBorderFavorite = 0xFFFF00_rgb .WithAlpha(0xFF);
	ui::Colour Appearance::DefaultBorderDisabled = 0x646464_rgb .WithAlpha(0xFF);

	Appearance::Appearance():
		texture(nullptr),

		VerticalAlign(AlignMiddle),
		HorizontalAlign(AlignCentre),

		BackgroundHover(DefaultBackgroundHover),
		BackgroundInactive(DefaultBackgroundInactive),
		BackgroundActive(DefaultBackgroundActive),
		BackgroundDisabled(DefaultBackgroundDisabled),

		TextHover(DefaultTextHover),
		TextInactive(DefaultTextInactive),
		TextActive(DefaultTextActive),
		TextDisabled(DefaultTextDisabled),

		BorderHover(DefaultBorderHover),
		BorderInactive(DefaultBorderInactive),
		BorderActive(DefaultBorderActive),
		BorderFavorite(DefaultBorderFavorite),
		BorderDisabled(DefaultBorderDisabled),

		Margin(1, 4),
		Border(1),

		icon(NoIcon)
	{}

	VideoBuffer const *Appearance::GetTexture()
	{
		return texture.get();
	}

	void Appearance::SetTexture(std::unique_ptr<VideoBuffer> texture)
	{
		this->texture = std::move(texture);
	}
}
