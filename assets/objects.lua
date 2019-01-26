objectsConfig = {
    fruitSmallBush = {
        food = 1;
    },

    fruitBush = {
        food = 3;
    }
}

objects = {
    smallBush = {
        texture = "assets/plants/small_bush.png",
        centerPosition = "true";
    },

    fruitSmallBush = {
        texture = "assets/plants/fruit_small_bush.png",
        centerPosition = "true",
        useConfig = "true";
    },

    bush = {
        texture = "assets/plants/bush.png",
        textureType = "single",
        useShadow = "true",
        shadowTexture = "assets/plants/bush_shadow.png",
        shadowX = -26,
        shadowY = -15;
    },

    fruitBush = {
        texture = "assets/plants/fruit_bush.png",
        useConfig = "true",
        useShadow = "true",
        shadowTexture = "assets/plants/bush_shadow.png",
        shadowX = -26,
        shadowY = -15;
    },

    tree = {
        texture = "assets/plants/tree.png",
        buildBlock = "false",
        movingBlock = "true",
        useShadow = "true",
        shadowTexture = "assets/plants/tree_shadow.png",
        shadowX = -57,
        shadowY = -18;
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
    }
}