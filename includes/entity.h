#pragma once
#include "raylib.h"
#include "sprite.h"
#include "texture_manager.h"

class Entity {
public:
	Entity(Texture2D* image, Vector2 pos, int itemId = 0, int itemCount = 1) : pos(pos), itemId(itemId), itemCount(itemCount) { sprite.SetUp(image); };

	Sprite sprite;
	Vector2 pos = {};
	
	int itemId;
	int itemCount;
	bool dead = false;

	void Update() { sprite.Update(pos); }
	void Draw() { sprite.Draw(pos); }
};