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
    hp = 1000,
    workerType = "farmer",

    init = function(building, owner)
        print("\"updatePlayer\" activated!")
        buildings.farm:registerTasks(owner)
    end,

    update = function(building, worker, owner)
    end,

    registerTasks = function(building, worker, owner)
        print("\"registerTasks\" activated!")
    end,

    drawUi = function(building, owner)

    end,

    onDestroy = function(owner)
        print("\"onDestroy\" activated!")
    end
}