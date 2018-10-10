tiles = {
    grass = {
        texture = "assets/map/terrain.png",
        colorBase = {141, 199, 60},
        colorVariation = {10, 40, 10},
        textureType = "multi",
        rows = 1,
        maxColumns = 3;
    },

    sand = {
        texture = "assets/map/terrain.png",
        colorBase = {205, 207, 89},
        colorVariation = {40, 10, 40},
        textureType = "multi",
        rows = 1,
        maxColumns = 3;
    },

    dirt = {
        texture = "assets/map/terrain.png",
        colorBase = {184, 174, 143},
        colorVariation = {20, 20, 40},
        textureType = "multi",
        rows = 1,
        maxColumns = 3;
    },

    water = {
        texture = "assets/map/water.png",
        colorBase = {116, 247, 250},
        colorVariation = {30, 30, 30},
        positionDiffY = 3,
        textureType = "animation",
        synchronizedAnim = true,
        rows = 1,
        maxColumns = 2,
        animations = {idle = {2, 0.8}, test = {3, 1.2}},
        buildBlock = true;
    },

    farm = {
        texture = "assets/map/farm.png",
        textureType = "animation",
        rows = 2,
        maxColumns = 3,
        animSpeed = 0.5;
    };
}

arraySize = 0
for index in pairs(tiles) do
    arraySize = arraySize + 1
end