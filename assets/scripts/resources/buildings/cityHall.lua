cityHall = {
    textureType = "single",
    objectType = "building",
    iconTexture = "icon_cityhall",
    positionDiffX = -26,
    positionDiffY = -12,
    buildBlock = true,
    movingBlock = true,
    tileWidth = 7,
    tileHeight = 4,

    name = "City Hall",
    description = "The most important place in the whole village.\nIts loss means the end of the game.",
    moneyCost = 0,
    woodCost = 0,
    stoneCost = 0,

    foodClock = Clock.new(),
    peopleClock = Clock.new(),

    seasonVariants = {
        WINTER = {
            customTextureName = "cityHall_winter";
        }
    },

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

    drawUi = function(building, worker, owner, userInterface, hud)
        --local size = Vector2f.new(150.0, 25.0)

        --hud:RecruitButton("villager", building)
    end,

    onDestroy = function(object, owner)
        -- GAME END
    end
}
