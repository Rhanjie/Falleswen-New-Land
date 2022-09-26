house = {
    textureType = "multi",
    rows = 1,
    maxColumns = 1,
    objectType = "building",
    iconTexture = "icon_house",
    positionDiffY = 14,
    buildBlock = true,
    movingBlock = true,
    tileWidth = 2,
    tileHeight = 3,

    name = "House",
    description = "House for your people. Can accommodate five men.",
    moneyCost = 0,
    woodCost = 105,
    stoneCost = 0,

    seasonVariants = {
        WINTER = {
            customTextureName = "house_winter";
        }
    },

    init = function(building, owner)
        owner:addMaxPeople(5)
    end,

    update = function(building, worker, owner)
    end,

    drawUi = function(building, worker, owner, window, layout)
    end,

    onDestroy = function(object, owner)
        owner:addMaxPeople(-5)
    end
}