#include "DecorationTool.h"
#include "graphics/Renderer.h"
#include "simulation/SimulationData.h"
#include "simulation/Simulation.h"
#include "gui/game/GameView.h"

std::unique_ptr<VideoBuffer> DecorationTool::GetIcon(int ToolID, Vec2<int> size)
{
	float lightness = std::max(std::max(Colour.Red, Colour.Green), Colour.Blue) / 2.0f + std::min(std::min(Colour.Red, Colour.Green), Colour.Blue) / 2.0f;
	uint8_t text_color_bw = lightness < 255 / 3 ? 240 : 50;
	auto bwColour = RGB(text_color_bw, text_color_bw, text_color_bw);

	auto texture = std::make_unique<VideoBuffer>(size);

	if (ToolID == DECO_SMUDGE)
		for (auto pos : size.OriginRect())
			texture->DrawPixel(pos, RGB(0, 0xFF - 5 * pos.X, 5 * pos.X));
	else if (ToolID == DECO_DRAW || ToolID == DECO_CLEAR)
		texture->BlendFilledRect(size.OriginRect(), Colour);
	else if (ToolID == DECO_NOISE)
	{
		for (auto pos : size.OriginRect())
		{
			if (pos.X < 2 || pos.X >= size.X - 2 || pos.Y < 2 || pos.Y >= size.Y - 2 || (pos.X / 2 + pos.Y / 2) % 2 == 1)
				texture->BlendPixel(pos, Colour);
			else
				texture->DrawPixel(pos, bwColour);
		}
	}
	else if (ToolID == DECO_OVERLAY)
	{
		for (auto pos : size.OriginRect())
		{
			bool in_box1 = pos.X >= 2 && pos.X < 15 && pos.Y >= 2 && pos.Y < 10;
			bool in_box2 = pos.X >= 10 && pos.X <= size.X - 2 && pos.Y >= 5 && pos.Y <= size.Y - 2;
			if (in_box1 && in_box2)
				texture->DrawPixel(pos, RGB(128, 128, 128));
			else if (in_box1)
				texture->DrawPixel(pos, Colour.NoAlpha());
			else if (in_box2)
				texture->DrawPixel(pos, RGB(255 - Colour.Red, 255 - Colour.Green, 255 - Colour.Blue));
			else
				texture->DrawPixel(pos, bwColour);
		}
	}
	else if (ToolID == DECO_DODGE || ToolID == DECO_BURN)
		texture->DrawFilledRect(size.OriginRect(), Colour.NoAlpha());
	else
		texture->DrawFilledRect(size.OriginRect(), bwColour);

	if (ToolID == DECO_CLEAR)
	{
		auto reverse = RGB(Colour.Red + 127, Colour.Green + 127, Colour.Blue + 127).WithAlpha(0xFF);
		texture->BlendChar(size / 2 - Vec2(4, 2), 0xE06C, reverse);
	}
	else
	{
		auto colour = Colour.NoAlpha().WithAlpha(0xFF);
		auto bwAlpha = bwColour.WithAlpha(0xFF);
		if (ToolID == DECO_ADD)
			texture->BlendChar(Vec2(11, 4), '+', colour);
		else if (ToolID == DECO_SUBTRACT)
			texture->BlendChar(Vec2(11, 4), '-', colour);
		else if (ToolID == DECO_MULTIPLY)
			texture->BlendChar(Vec2(11, 3), 'x', colour);
		else if (ToolID == DECO_DIVIDE)
			texture->BlendChar(Vec2(11, 4), '/', colour);
		else if (ToolID == DECO_SPONGE)
		{
			texture->BlendChar(Vec2(5, 4), 'S', colour);
			texture->BlendChar(Vec2(11, 4), '-', colour);
			texture->BlendChar(Vec2(17, 4), '-', colour);
		}
		else if (ToolID == DECO_SATURATE)
		{
			texture->BlendChar(Vec2(5, 4), 'S', colour);
			texture->BlendChar(Vec2(11, 4), '+', colour);
			texture->BlendChar(Vec2(17, 4), '+', colour);
		}
		else if (ToolID == DECO_BURN)
		{
			texture->BlendChar(Vec2(5, 4), 'L', bwAlpha);
			texture->BlendChar(Vec2(11, 4), '-', bwAlpha);
			texture->BlendChar(Vec2(17, 4), '-', bwAlpha);
		}
		else if (ToolID == DECO_DODGE)
		{
			texture->BlendChar(Vec2(5, 4), 'L', bwAlpha);
			texture->BlendChar(Vec2(11, 4), '+', bwAlpha);
			texture->BlendChar(Vec2(17, 4), '+', bwAlpha);
		}
		else if (ToolID == DECO_MULTIPLY2)
			texture->BlendChar(Vec2(10, 4), 'M', colour);
		else if (ToolID == DECO_SCREEN)
			texture->BlendChar(Vec2(11, 4), 'S', colour);
	}
	return texture;
}

void DecorationTool::Draw(Simulation * sim, Brush const &brush, ui::Point position)
{
	sim->ApplyDecorationPoint(position.X, position.Y, Colour.Red, Colour.Green, Colour.Blue, Colour.Alpha, ToolID, brush);
}

void DecorationTool::DrawLine(Simulation * sim, Brush const &brush, ui::Point position1, ui::Point position2, bool dragging)
{
	sim->ApplyDecorationLine(position1.X, position1.Y, position2.X, position2.Y, Colour.Red, Colour.Green, Colour.Blue, Colour.Alpha, ToolID, brush);
}

void DecorationTool::DrawRect(Simulation * sim, Brush const &brush, ui::Point position1, ui::Point position2)
{
	sim->ApplyDecorationBox(position1.X, position1.Y, position2.X, position2.Y, Colour.Red, Colour.Green, Colour.Blue, Colour.Alpha, ToolID);
}

void DecorationTool::DrawFill(Simulation * sim, Brush const &brush, ui::Point position)
{
	auto &rendererFrame = gameView->GetRendererFrame();
	if (!rendererFrame.Size().OriginRect().Contains(position))
	{
		return;
	}
	auto loc = RGB::Unpack(rendererFrame[position]);
	if (ToolID == DECO_CLEAR)
		// TODO: this is actually const-correct
		sim->ApplyDecorationFill(rendererFrame, position.X, position.Y, 0, 0, 0, 0, loc.Red, loc.Green, loc.Blue);
	else
		sim->ApplyDecorationFill(rendererFrame, position.X, position.Y, Colour.Red, Colour.Green, Colour.Blue, Colour.Alpha, loc.Red, loc.Green, loc.Blue);
}

