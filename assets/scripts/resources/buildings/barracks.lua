barracks = {
    textureType = "single",
    objectType = "building",
    iconTexture = "icon_house",
    positionDiffX = 0,
    positionDiffY = 12,
    buildBlock = true,
    movingBlock = true,
    tileWidth = 2,
    tileHeight = 2,

    name = "Barracks",
    description = "In this building you can get new recruit to your army.",
    moneyCost = 0,
    woodCost = 105,
    stoneCost = 0,

    init = function(building, owner)
    end,

    update = function(building, worker, owner)
    end,

    drawUi = function(building, worker, owner, userInterface)
        --local size = Vector2f.new(200.0, 25.0)

        if userInterface:Button(5.0, 5.0, 100.0, 15.0, "Recruit a warrior", nil) then
            print("Recruited a warrior!")
        
            owner:addWarrior("warrior", building)
        end
    end,

    onDestroy = function(object, owner)
    end
}