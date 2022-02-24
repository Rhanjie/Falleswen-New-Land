wallCornerDown = {
    textureType = "single",
    rows = 1,
    maxColumns = 2,
    objectType = "building",
    iconTexture = "icon_house",
    positionDiffY = 14,
    buildBlock = true,
    movingBlock = true,
    tileWidth = 1,
    tileHeight = 1,

    name = "Wall Corner Down",
    description = "A wall.",
    moneyCost = 0,
    woodCost = 5,
    stoneCost = 2,
    iconTexture="icon_wall",
    brushType = "wall",

    init = function(building, owner)

    end,

    update = function(building, worker, owner)
    end,

    drawUi = function(building, worker, owner, window, layout)
    end,

    onDestroy = function(object, owner)
        owner:addMaxPeople(-5)
    end
}
