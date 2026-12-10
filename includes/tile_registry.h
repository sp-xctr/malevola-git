#pragma once
#include <vector>

namespace blocktype {
    inline constexpr bool SOLID = true;
    inline constexpr bool UNSOLID = false;
};

enum TILE {
    //T_NONE,
    T_AIR,
    T_DIRT,
    T_STONE,
    T_COPPER,
    T_BLACKSTONE,
};

struct TileDef {
    const char* textureKey;
    bool isSolid;
    int dropItemId;
};

class TileRegistry {
public:
    void Register(int id, TileDef td);
    TileDef &Get(int id) { return defs[id]; };

private:
    std::vector<TileDef> defs;
};
