buildingsConfig = {
    cityHall = {
        name = "City Hall",
        description = "This is a main building that is the heart of the entire city.",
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
        description = "A building that collects wood and sends it to stockpile.",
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
        positionDiffY = 16,
        buildBlock = "true",
        tileWidth = 2,
        tileHeight = 2
    },

    house = {
        texture = "assets/buildings/house.png",
        textureType = "single",
        objectType = "building",
        positionDiffY = 16,
        buildBlock = "true",
        tileWidth = 1,
        tileHeight = 1
    },

    woodCamp = {
        texture = "assets/buildings/wood_camp.png",
        textureType = "single",
        objectType = "building",
        positionDiffX = -19,
        positionDiffY = 14,
        buildBlock = "true",
        tileWidth = 2,
        tileHeight = 1
    }
}