farm = {
    texture = "assets/buildings/farm.png",
    textureType = "single",
    objectType = "building",
    iconTexture = "icon_farm",
    positionDiffY = 14,
    buildBlock = true,
    movingBlock = true,
    tileWidth = 1,
    tileHeight = 1,
    useShadow = true,

    name = "Farm",
    description = "A wheat farm.",

    hp = 1000,
    moneyCost = 0,
    woodCost = 3,
    stoneCost = 0,
    buildTime = 0,
    workerType = "farmer",

    init = function(building, owner)
        print("\"updatePlayer\" activated!")
        farm:registerTasks(owner)
    end,

    update = function(building, worker, owner)
    end,

    drawUi = function(building, owner)

    end,

    onDestroy = function(owner)
        print("\"onDestroy\" activated!")
    end
}