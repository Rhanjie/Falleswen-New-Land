fruitpickerCamp = {
    textureType = "single",
    objectType = "building",
    iconTexture = "iconResourceFood",
    positionDiffY = 24,
    buildBlock = true,
    movingBlock = true,
    tileWidth = 1,
    tileHeight = 1,


    name = "Fruitpicker's Camp",
    description = "The building is used to pick nearby ripe\nfruit to replenish the granary",

    hp = 1000,
    moneyCost = 0,
    woodCost = 10,
    stoneCost = 0,
    buildTime = 0,
    workerType = "fruitpicker",

    seasonVariants = {
        WINTER = {
            customTextureName = "fruitpickerCamp_winter";
        }
    },

    init = function(building, owner, hud)
        local worker = building:createWorker()
        local resources = createStringVector()
        resources:add("treeFruit")
        resources:add("bushFruit")

        local backToWork = TaskGoTo.new("Returning to the work", worker, building.entranceTile.index, true, "walk")
        backToWork:setBehaviourIfSuccess(function()
            --TODO: Temporary code
            if building.currentSeason == SeasonType.AUTUMN or building.currentSeason == SeasonType.WINTER then
                worker:wait(2)
                worker:resetCurrentTask()

                do return end
            end

            worker:changeTask("findWheat")
        end )

        backToWork:setBehaviourIfFail(function()
            worker:wait(2)
            worker:resetCurrentTask()
        end )

        local findWheat = TaskGoTo.new("Finding the ripe fruits", worker, resources, 10, false, "walk")
        findWheat:setBehaviourIfSuccess(function()
            print(building.currentSeason)

            --TODO: Temporary code
            if building.currentSeason == SeasonType.AUTUMN or building.currentSeason == SeasonType.WINTER then
                worker:changeTask("backToWork")

                do return end
            end

            worker:changeTask("gatherFruits")
        end )

        findWheat:setBehaviourIfFail(function()
            worker:wait(2)
            worker:resetCurrentTask()
        end )

        local gatherFruits = TaskGather.new("Gathering", worker, resources, 10, false, "gather")
        gatherFruits:setBehaviourIfSuccess(function()
            worker:changeTask("bringFruits")
        end )

        gatherFruits:setBehaviourIfFail(function()
            worker:wait(2)
            worker:changeTask("backToWork")
        end )

        local bringFruits = TaskGoTo.new("Carrying the fruits", worker, building.entranceTile.index, true, "walkWithStuff")
        bringFruits:setBehaviourIfSuccess(function()
            building.occupiedSpace = building.occupiedSpace + 2
            worker:finishCurrentTask()
        end )

        bringFruits:setBehaviourIfFail(function()
            worker:wait(2)
            worker:resetCurrentTask()
        end )

        local stockpileIndex = owner.cityHall.entranceTile.index
        local backToStockpile = TaskGoTo.new("Taking fruits to the stockpile", worker, stockpileIndex, true, "walkWithStuff")
        backToStockpile:setBehaviourIfSuccess(function()
            owner:addResource("food", building.occupiedSpace)
            worker:finishCurrentTask()
        end )

        backToStockpile:setBehaviourIfFail(function()
            worker:wait(2)
            worker:resetCurrentTask()
        end )

        worker:defineTaskGoTo("backToWork", backToWork)
        worker:defineTaskGoTo("findWheat", findWheat)
        worker:defineTaskGather("gatherFruits", gatherFruits)
        worker:defineTaskGoTo("bringFruits", bringFruits)
        worker:defineTaskGoTo("backToStockpile", backToStockpile)

        worker:changeTask("backToWork")
    end,

    update = function(building, worker, owner, hud)
        if building.worker ~= nil and building.worker.isIdle then
            if building.occupiedSpace >= building.capacity then
                building.worker:changeTask("backToStockpile")
                building.occupiedSpace = 0
            else
                building.worker:changeTask("backToWork")
            end
        end
    end,

    drawUi = function(building, worker, owner, userInterface)
        if userInterface:Button(5.0, 5.0, 100.0, 15.0, "Add 50 food", nil) then
            owner:addResource("food", 50)
        end
    end,

    onDestroy = function(object, owner)
    end
}