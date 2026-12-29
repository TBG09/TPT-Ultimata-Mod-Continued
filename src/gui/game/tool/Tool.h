#pragma once
#include "common/String.h"
#include "common/Vec2.h"
#include "graphics/Pixel.h"
#include "graphics/VideoBuffer.h"
#include "gui/interface/Point.h"
#include "simulation/StructProperty.h"
#include "simulation/MenuSection.h"
#include <memory>
#include <optional>

class Simulation;
class Brush;
struct Particle;

class Tool
{
public:
	std::unique_ptr<VideoBuffer> (*textureGen)(int, Vec2<int>) = nullptr;

	int ToolID = 0;
	String Name = "NULL";
	String Description = "NULL Tool, does NOTHING";
	ByteString Identifier = "DEFAULT_TOOL_INVALID";
	RGB Colour = 0xFFFFFF_rgb;
	bool Blocky = false;
	float Strength = 1.0f;
	bool shiftBehaviour = false;
	bool ctrlBehaviour = false;
	bool altBehaviour = false;
	int MenuSection = SC_TOOL;
	bool MenuVisible = true;
	int MenuSort = 0;

	Tool() = default;

	Tool(int id, String name, String description,
		RGB colour, ByteString identifier, std::unique_ptr<VideoBuffer> (*textureGen)(int, Vec2<int>) = nullptr, bool blocky = false
	):
		textureGen(textureGen),
		ToolID(id),
		Name(name),
		Description(description),
		Identifier(identifier),
		Colour(colour),
		Blocky(blocky)
	{}

	Tool(int id, ByteString identifier) : ToolID(id), Identifier(identifier)
	{}

	virtual ~Tool()
	{}

	std::unique_ptr<VideoBuffer> GetTexture(Vec2<int>);
	virtual void Click(Simulation * sim, Brush const &brush, ui::Point position);
	virtual void Draw(Simulation * sim, Brush const &brush, ui::Point position);
	virtual void DrawLine(Simulation * sim, Brush const &brush, ui::Point position1, ui::Point position2, bool dragging);
	virtual void DrawRect(Simulation * sim, Brush const &brush, ui::Point position1, ui::Point position2);
	virtual void DrawFill(Simulation * sim, Brush const &brush, ui::Point position);

	virtual void Drag(Simulation *sim, const Brush &brush, ui::Point position1, ui::Point position2)
	{
	}

	virtual void Select(int toolSelection)
	{
	}
};

class GameModel;

class TextTool: public Tool
{
public:
	GameModel * gameModel;
	TextTool(GameModel *model):
		Tool(0, "TEXT", "Text tool. Click on a spot to place text, you can drag the marker before placing.", 0x000000_rgb, "DEFAULT_UI_TEXT", TextTool::GetIcon),
		gameModel(model)
	{}
	static std::unique_ptr<VideoBuffer> GetIcon(int toolID, Vec2<int> size);
	virtual ~TextTool() {}
	void Click(Simulation * sim, Brush const &brush, ui::Point position) override;
	void Draw(Simulation * sim, Brush const &brush, ui::Point position) override {}
	void DrawLine(Simulation * sim, Brush const &brush, ui::Point position1, ui::Point position2, bool dragging = false) override {}
	void DrawRect(Simulation * sim, Brush const &brush, ui::Point position1, ui::Point position2) override {}
	void DrawFill(Simulation * sim, Brush const &brush, ui::Point position) override {}
};

class RulerTool: public Tool
{
public:
	GameModel * gameModel;
	RulerTool(GameModel *model):
		Tool(0, "RULR", "Ruler. Click two points to measure distance.", 0x000000_rgb, "DEFAULT_UI_RULER", RulerTool::GetIcon),
		gameModel(model)
	{}
	static std::unique_ptr<VideoBuffer> GetIcon(int toolID, Vec2<int> size);
	virtual ~RulerTool() {}
	void Click(Simulation * sim, Brush const &brush, ui::Point position) override;
	void Draw(Simulation * sim, Brush const &brush, ui::Point position) override {}
	void DrawLine(Simulation * sim, Brush const &brush, ui::Point position1, ui::Point position2, bool dragging = false) override {}
	void DrawRect(Simulation * sim, Brush const &brush, ui::Point position1, ui::Point position2) override {}
	void DrawFill(Simulation * sim, Brush const &brush, ui::Point position) override {}
};

class TransformTool: public Tool
{
public:
	GameModel * gameModel;
	TransformTool(GameModel *model):
		Tool(0, "TRFM", "Transform tool. Select a rectangle and resize and rotate selection.", 0x9bbccc_rgb, "DEFAULT_UI_TRANSFORM", nullptr),
		gameModel(model)
	{}
	virtual ~TransformTool() {}
	void Click(Simulation * sim, Brush const &brush, ui::Point position) override;
	void Draw(Simulation * sim, Brush const &brush, ui::Point position) override {}
	void DrawLine(Simulation * sim, Brush const &brush, ui::Point position1, ui::Point position2, bool dragging = false) override {}
	void DrawRect(Simulation * sim, Brush const &brush, ui::Point position1, ui::Point position2) override {}
	void DrawFill(Simulation * sim, Brush const &brush, ui::Point position) override {}
};

class ConfigTool: public Tool
{
public:
	GameModel * gameModel;
	ConfigTool(GameModel *model):
		Tool(0, "CNFG", "Config tool. Allows you to configurate certain particles like WIFI or QLOG by clicking on them.", 0x05e377_rgb, "DEFAULT_UI_CONFIG", nullptr),
		gameModel(model)
	{}
	virtual ~ConfigTool() {}
	void Click(Simulation * sim, Brush const &brush, ui::Point position) override;
	void Draw(Simulation * sim, Brush const &brush, ui::Point position) override {}
	void DrawLine(Simulation * sim, Brush const &brush, ui::Point position1, ui::Point position2, bool dragging = false) override {}
	void DrawRect(Simulation * sim, Brush const &brush, ui::Point position1, ui::Point position2) override {}
	void DrawFill(Simulation * sim, Brush const &brush, ui::Point position) override {}
};

class PropertyTool2: public Tool
{
public:
	PropertyTool2():
		Tool(0, "PRP2", "Multi-Property Drawing Tool. Use to alter the properties of elements in the field.", 0xfe7700_rgb, "DEFAULT_UI_PROPERTY2", nullptr)
	{}

	std::vector<std::tuple<StructProperty::PropertyType, PropertyValue, int, size_t>> props;
	std::tuple<StructProperty::PropertyType, PropertyValue, int, size_t> change_type;
	bool changed_type = false;
	int counter = 0;

	void OpenWindow(Simulation *sim);
	virtual ~PropertyTool2() {}
	virtual void SetProperty(Simulation *sim, ui::Point position);
	void Click(Simulation * sim, Brush const &brush, ui::Point position) override {}
	void Draw(Simulation *sim, Brush const &brush, ui::Point position) override;
	void DrawLine(Simulation * sim, Brush const &brush, ui::Point position1, ui::Point position2, bool dragging = false) override;
	void DrawRect(Simulation * sim, Brush const &brush, ui::Point position1, ui::Point position2) override;
	void DrawFill(Simulation * sim, Brush const &brush, ui::Point position) override;
};
