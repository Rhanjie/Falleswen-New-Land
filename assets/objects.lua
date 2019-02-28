objects = {
    smallBush = {
        texture = "assets/plants/small_bush.png",
        centerPosition = "true";
    },
    fruitSmallBush = {
        texture = "assets/plants/fruit_small_bush.png",
        centerPosition = "true",
        config = {
            food = 1;
        }
    },

    bush = {
        texture = "assets/plants/bush.png",
        colorVariation = {35, 35, 35},
        textureType = "single",
        useShadow = "true",
        shadowTexture = "assets/plants/shadow.png",
        shadowX = -4,
        shadowY = -5,
        shadowScale = 0.8,
    },
    fruitBush = {
        texture = "assets/plants/fruit_bush.png",
        colorVariation = {35, 35, 35},
        useShadow = "true",
        shadowTexture = "assets/plants/shadow.png",
        shadowX = -4,
        shadowY = -5,
        shadowScale = 0.8,
        config = {
            food = 3;
        };
    },

    tree1 = {
        texture = "assets/plants/tree.png",
        colorVariation = {35, 35, 35},
        buildBlock = "false",
        movingBlock = "true",
        useShadow = "true",
        shadowTexture = "assets/plants/shadow.png",
        shadowX = -6,
        shadowY = -8,
        shadowScale = 1;
    },
    tree2 = {
        texture = "assets/plants/tree2.png",
        colorVariation = {35, 35, 35},
        buildBlock = "false",
        useShadow = "true",
        shadowTexture = "assets/plants/shadow.png",
        shadowX = -7,
        shadowY = -8,
        shadowScale = 1.3;
    },
    tree3 = {
        texture = "assets/plants/tree3.png",
        colorVariation = {35, 35, 35},
        buildBlock = "false",
        useShadow = "true",
        shadowTexture = "assets/plants/shadow.png",
        shadowX = -10,
        shadowY = -15,
        shadowScale = 2;
    },
    tree4 = {
        texture = "assets/plants/tree4.png",
        colorVariation = {35, 35, 35},
        buildBlock = "false",
        useShadow = "true",
        shadowTexture = "assets/plants/shadow.png",
        shadowX = -10,
        shadowY = -13,
        shadowScale = 1.5;
    },

    farmland = {
        texture = "assets/plants/farmland.png",
        textureType = "multi",
        rows = 1,
        maxColumns = 4,
        positionDiffY = 14,
        colorVariation = {35, 35, 35},
        buildBlock = "false",
        useShadow = "false",
    },

    flowers1 = {
        texture = "assets/plants/flowers1.png"
    },
    flowers2 = {
        texture = "assets/plants/flowers2.png"
    },
    flowers3 = {
        texture = "assets/plants/flowers3.png"
    },
    flowers4 = {
        texture = "assets/plants/flowers4.png"
    },
    flowers5 = {
        texture = "assets/plants/rocks1.png"
    },
    flowers6 = {
        texture = "assets/plants/rocks2.png"
    },
}