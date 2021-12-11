cityHall = {
    textureType = "multi",
    objectType = "building",
    iconTexture = "icon_cityhall",
    positionDiffY = 15,
    buildBlock = true,
    movingBlock = true,
    rows = 1,
    maxColumns = 4,
    tileWidth = 2,
    tileHeight = 2,

    name = "City Hall",
    description = "A heart of the entire city.",
    moneyCost = 0,
    woodCost = 0,
    stoneCost = 0,

    foodClock = Clock.new(),
    peopleClock = Clock.new(),

    init = function(building, owner)
        owner:addPeople(250)
        owner:addMaxPeople(500)
        owner:addBasicBuildings()
    end,

    update = function(building, worker, owner)
        local multiplier = owner.foodMultiplier

        --if owner.people > 0 then
        --    if cityHall.foodClock:getElapsedTime():asSeconds() >= 5 * multiplier * (1.0 / owner.people) then
        --        if owner:getResource("food") > 0 then
        --            owner:addResource("food", -1)
        --
        --        else
        --            --TODO: Game over
        --        end
        --
        --        cityHall.foodClock:restart()
        --    end
        --end

        --if cityHall.peopleClock:getElapsedTime():asSeconds() >= 1 then
        --    if owner.people < owner.maxPeople then
        --        owner:addPeople(1)
        --    end
        --
        --    cityHall.peopleClock:restart()
        --end
    end,

    drawUi = function(building, worker, owner, userInterface)
        --local size = Vector2f.new(150.0, 25.0)

        if userInterface:Button(5.0, 5.0, 100.0, 15.0, "Recruit Villager", nil) then
            owner:recruitVillager()
        end
    end,

    onDestroy = function(object, owner)
        -- GAME END
    end
}
