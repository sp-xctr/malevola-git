#include "player.h"
#include "raymath.h"
#include <cassert>
#include <iostream>

enum class Axis {Horizontal, Vertical};

Player::Player() {
    pos.x = 100 * tile_size;
    pos.y = 360 * tile_size;
}

Player::~Player() = default;

void Player::Draw() { sprite.Draw(pos); }

void Player::Input(float dt) {
    direction.x = 0;

    if (IsKeyDown(KEY_D)) {
        direction.x = 1;
    }
    if (IsKeyDown(KEY_A)) {
        direction.x = -1;
    }
    if (IsKeyPressed(KEY_TAB)) {
        if (inventoryState) {
            inventoryState = false;
        }
        else { inventoryState = true; }
    }
    if (inventoryState && IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && !heldItem.isHeld) {
        int clickedSlot = GetClickedSlot();

        heldItem = GetInventorySlot(clickedSlot);
        if (heldItem.itemId != I_NONE) {
            heldItem.isHeld = true;
            SetInventorySlot(clickedSlot, { I_NONE, 0, 0, false });
        }
    }
    else if (inventoryState && IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && heldItem.isHeld) {
        int clickedSlot = GetClickedSlot();
        ItemData* clicked_inventory_slot = &GetInventorySlot(clickedSlot);

        if (clickedSlot == -1) {
            Vector2 pos = world->GetTileAtMousePos().second;
            world->SetTile(pos.x, pos.y, heldItem.itemId);
            if (heldItem.count > 1) { heldItem.count -= 1; }
            else { ClearHeldItem(); };
        }
        else if (heldItem.itemId != clicked_inventory_slot->itemId) {
            buffer = GetInventorySlot(clickedSlot);
            SetInventorySlot(clickedSlot, { heldItem.itemId, heldItem.count, heldItem.durability, false });
            heldItem = buffer;
            heldItem.isHeld = true;
            inventory_count -= 1; // works rn but probably will introduce a ton of bugs
        }
        else if (heldItem.itemId == clicked_inventory_slot->itemId) {
            clicked_inventory_slot->count += heldItem.count;
            ClearHeldItem();
            inventory_count -= 1;
        }
    }

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
        tdfp = world->GetTileAtMousePos();

        if (tdfp.first.isSolid) {
            elapsed += 1000 * dt;

            if (elapsed >= 100) {
                Mine(tdfp.first);
                elapsed = 0;
            }
        }
        else { elapsed = 0; }
    }
}

bool Player::Collision(auto type) {
    Rectangle* h = &sprite.hitbox;

    int x, y, tileId;

    if (type == Axis::Vertical) {
        if (velocity_y >= 0) {
            // bottom side
            int b1 = (int)((h->y + h->height));
            x = ((h->x + h->width / 2) / tile_size);
            y = b1 / tile_size;
            tileId = world->GetTile(x, y);

            if (tile_reg->Get(tileId).isSolid) {
                if (b1 > y * tile_size) {
                    pos.y = (y * tile_size) - h->height - (h->height * sprite.h_posy_offset);
                    velocity_y = 0;
                    return true;
                }
            }
        }
        if (velocity_y < 0) {
            // top side
            int t1 = (int)(h->y);
            x = floorf((h->x + h->width / 2) / tile_size);
            y = (t1 / tile_size);
            tileId = world->GetTile(x, y);

            if (tile_reg->Get(tileId).isSolid) {
                if (t1 < y * tile_size) {
                    pos.y = ((y + 1) * tile_size) - (h->height * sprite.h_posy_offset);;
                    velocity_y = 0;
                }
            }
        }
    }
    if (type == Axis::Horizontal) {
        if (direction.x > 0) {
            // right side
            int r1 = (int)(h->x + h->width);
            x = (int)floorf(r1 / tile_size);
            y = (int)floorf(h->y + (h->height / 2)) / tile_size;
            tileId = world->GetTile(x, y);

            if (tile_reg->Get(tileId).isSolid) {
                if (r1 > x * tile_size) {
                    pos.x = (x * tile_size) - h->width - (h->width * sprite.h_posx_offset);
                }
            }
        }
        if (direction.x < 0) {
            // left side
            x = (int)floorf(h->x / (float)tile_size);
            y = (int)floorf((h->y + h->height / 2) / (float)tile_size);

            if (tile_reg->Get(world->GetTile(x, y)).isSolid) {
                pos.x = ((x + 1) * tile_size) - (h->width * sprite.h_posx_offset); // still not fixed
            }
        }
    }
    return false;
}

void Player::Mine(TileDef& td) {
    Vector2 world_pos = GetScreenToWorld2D(GetMousePosition(), *cam);

    float dist = Vector2Distance(pos, world_pos);
    if (dist / tile_size > mine_range) { return; };

    world->SetTile(tdfp.second.x, tdfp.second.y, T_AIR);

    spawn_entity(Entity{tman->GetTexture(tdfp.first.textureKey), world_pos, tdfp.first.dropItemId, item_reg->Get(tdfp.first.dropItemId).drop_count});
}

// inventory shit

void Player::AddItem(int itemId, int count) {
    for (auto &i : inventory) {
        if (itemId == i.itemId) {
            i.count += count;
        }
        else if (inventory_count <= 40 && itemId != i.itemId) {
            SetInventorySlot(inventory_count, ItemData{I_DIRT, 1});
            inventory_count += 1;
        }
    }
}

int Player::GetClickedSlot() {
    int index = -1;
    Vector2 mouse_pos = GetMousePosition();

    for (int i{}; i < slot_rectangles.size(); i++) {
        if (CheckCollisionPointRec(mouse_pos, slot_rectangles[i])) {
            index = i;
            break;
        }
    }
    return index;
}

void Player::SetInventorySlot(int index, ItemData data) {
    assert(index <= inventory.size());
    inventory[index] = data;
}

ItemData& Player::GetInventorySlot(int index) {
    if (index < 0) {
        return inventory[0];
    }
    return inventory[index];
}

void Player::ClearHeldItem() {
    heldItem = { 0, 0, 0, false };
}

// seed: 5421710019781524683

void Player::CalcInvUIPoints() {
    float size = 48.0f;

    for (int y = 1; y < 5; y++) {
        for (int x = 1; x < 11; x++) {
            slot_rectangles.push_back({ (float)((x * size) + x), (float)((y * size) + y), size, size });
        }
    }

    for (int i{}; i < 10; i++) {
        AddItem(I_DIRT, 1);
    }
}

void Player::DrawInventory() {
    int index = 0;
    ItemData item;
    ItemDef itemdef;
    for (auto& rec : slot_rectangles) {
        DrawRectangleLines(rec.x, rec.y, rec.width, rec.height, Color{ 0, 0, 0, 255 });
        item = GetInventorySlot(index);
        index += 1;
        if (item.itemId == I_NONE) {
            continue;
        }

        itemdef = item_reg->Get(item.itemId);
        DrawTexture(*tman->GetTexture(itemdef.iconKey), (int)rec.x, (int)rec.y, WHITE);
        DrawText(TextFormat("%d", item.count), (int)rec.x + 7, (int)rec.y + 7, 10, WHITE);
    }
    if (heldItem.isHeld) {
        itemdef = item_reg->Get(heldItem.itemId);
        Vector2 mp = GetMousePosition();
        DrawTexture(*tman->GetTexture(itemdef.iconKey), mp.x, mp.y, WHITE);
    }
}

void Player::Move(float dt) {
    direction = Vector2Normalize(direction);

    pos.x += direction.x * speed * dt;
    sprite.Update(pos);
    Collision(Axis::Horizontal);

    velocity_y += gravity * dt;
    pos.y += velocity_y * dt;
    sprite.Update(pos);

    is_grounded = Collision(Axis::Vertical);

    if (is_grounded) {
        velocity_y = 0.0f;
    }

    if (IsKeyPressed(KEY_SPACE) && is_grounded) {
        velocity_y = jump_strength;
        is_grounded = false;
    }
}

void Player::Update(float dt) {
    Input(dt);

    Move(dt);
}
