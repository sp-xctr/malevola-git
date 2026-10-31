#pragma once

#include <vector>
#include "tile_registry.h"
#include "raylib.h"

typedef std::pair<TileDef, Vector2> TILEDEF_POS;

class World {
public:
	World(int width, int height)
		: width(width), height(height), tiles(width * height, 0)  {};

	const int width;
	const int height;
	const int world_size = width * height;
	const int tile_size = 16;

	TileRegistry *tile_reg = nullptr;
	Camera2D *cam = nullptr;

	int GetTile(int x, int y);
	void SetTile(int x, int y, int tile);

	TILEDEF_POS GetTileAtMousePos();
	void GenerateWorld();

private:
	std::vector<int> tiles;
};
