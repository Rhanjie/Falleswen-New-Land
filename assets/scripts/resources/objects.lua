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

    tree = {
        texture = "assets/plants/trees.png",
        colorVariation = {50, 50, 50},
        textureType = "multi",
        rows = 4,
        maxColumns = 1,

        objectType = "plant",
        growMinTime = 10,
        growMaxTime = 20,
        rotationSpeed = 2,
        rotationPower = 1.2,
        rotationRandomize = "true",

        buildBlock = "false",
        movingBlock = "true",

        useShadow = "true",
        shadowTexture = "assets/plants/shadow.png",
        shadowX = -6,
        shadowY = -8,
        shadowScale = 1,
    },

    farmland = {
        texture = "assets/plants/farmland.png",
        textureType = "multi",
        rows = 1,
        maxColumns = 4,
        positionDiffY = 14,
        colorVariation = {35, 35, 35},

        objectType = "plant",
        growMinTime = 10,
        growMaxTime = 20,
        rotationSpeed = 3,
        rotationPower = 1.5,
        rotationRandomize = "false",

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