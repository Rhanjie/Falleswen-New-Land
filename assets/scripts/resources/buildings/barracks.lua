barracks = {
    textureType = "single",
    objectType = "building",
    iconTexture = "icon_house",
    positionDiffX = 0,
    positionDiffY = 12,
    buildBlock = true,
    movingBlock = true,
    tileWidth = 3,
    tileHeight = 3,

    name = "Barracks",
    description = "In this building you can get new recruit to your army.",
    moneyCost = 0,
    woodCost = 105,
    stoneCost = 35,

    seasonVariants = {
        WINTER = {
            --customTextureName = "barracks_winter";
        }
    },

    init = function(building, owner)
    end,

    update = function(building, worker, owner)
    end,

    drawUi = function(building, worker, owner, userInterface, hud)
        --local size = Vector2f.new(200.0, 25.0)

        hud:RecruitButton("warrior", building)
    end,

    onDestroy = function(object, owner)
    end
}