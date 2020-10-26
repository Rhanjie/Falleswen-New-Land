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
    woodCost = 10,
    stoneCost = 5,

    init = function(building, owner)
        --TODO: To be removed when arc retrieves the create button
        owner:addWarrior("warrior", building)
        owner:addWarrior("warrior", building)
        owner:addWarrior("warrior", building)
    end,

    update = function(building, worker, owner)
    end,

    drawUi = function(building, worker, owner, window, layout)
        local size = Vector2f.new(200.0, 25.0)

        layout.at.x = UIWindowGetCenter(window, size, layout.at.y).left

        if UIButton(window, size, layout, "Recruit a warrior", nil, nil, true) == 2 then
            print("Recruited a warrior!")

            owner:addWarrior("warrior", building)
        end
    end,

    onDestroy = function(object, owner)
    end
}