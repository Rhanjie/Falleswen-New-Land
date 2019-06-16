buildingsConfig = {
    cityHall = {
        name = "City Hall",
        description = "A heart of the entire city.",
        cost = 0,
        buildTime = 0,
        hp = 1000
    },

    house = {
        name = "House",
        description = "House for your people. Can accommodate five people.",
        cost = 0,
        buildTime = 0,
        hp = 1000
    },

    woodCamp = {
        name = "Wood Camp",
        description = "A woodcutter's camp. He collects wood and sends it to the stockpile.",
        cost = 0,
        buildTime = 0,
        hp = 1000
    },

    farm = {
        name = "Farm",
        description = "A wheat farm.",
        cost = 0,
        buildTime = 0,
        hp = 1000
    }
}

buildings = {
    cityHall = {
        texture = "assets/buildings/city_hall.png",
        textureType = "single",
        objectType = "building",
        iconTexture = "icon_cityhall",
        positionDiffY = 5,
        buildBlock = "true",
        movingBlock = "true",
        tileWidth = 2,
        tileHeight = 2,
        useShadow = "true",

        name = "City Hall",
        description = "A heart of the entire city.",
        moneyCost = 0,
        woodCost = 0,
        stoneCost = 0
    },

    house = {
        texture = "assets/buildings/house.png",
        textureType = "multi",
        rows = 1,
        maxColumns = 2,
        objectType = "building",
        iconTexture = "icon_house",
        positionDiffY = 14,
        buildBlock = "true",
        movingBlock = "true",
        tileWidth = 1,
        tileHeight = 1,
        useShadow = "true",

        name = "House",
        description = "House for your people. Can accommodate five men.",
        moneyCost = 0,
        woodCost = 5,
        stoneCost = 2
    },

    woodCamp = {
        texture = "assets/buildings/wood_camp.png",
        textureType = "single",
        objectType = "building",
        iconTexture = "icon_woodcamp",
        positionDiffX = -32,
        positionDiffY = 0,
        buildBlock = "true",
        movingBlock = "true",
        tileWidth = 2,
        tileHeight = 1,
        useShadow = "true",

        name = "Wood Camp",
        description = "A woodcutter's camp.\n",
        moneyCost = 0,
        woodCost = 3,
        stoneCost = 0
    },

    farm = {
        texture = "assets/buildings/farm.png",
        textureType = "single",
        objectType = "building",
        iconTexture = "icon_farm",
        positionDiffY = 14,
        buildBlock = "true",
        movingBlock = "true",
        tileWidth = 1,
        tileHeight = 1,
        useShadow = "true",

        name = "Farm",
        description = "A wheat farm.",
        cost = 0,
        buildTime = 0,
        hp = 1000
    }
}