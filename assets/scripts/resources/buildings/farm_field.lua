farm_field = {
    textureType = "single",
    rows = 1,
    maxColumns = 6,
    objectType = "building",
    iconTexture = "farm_field",
    positionDiffY = 14,
    buildBlock = true,
    movingBlock = true,
    tileWidth = 1,
    tileHeight = 1,

    name = "Field",
    description = "NULL",
    moneyCost = 0,
    woodCost = 5,
    stoneCost = 2,

    brushType = "rectangular",

    init = function(building, owner)

    end,

    update = function(building, worker, owner)
    end,

    drawUi = function(building, worker, owner, window, layout)
    end,

    onDestroy = function(object, owner)
    end
}
