woodCamp = {
    texture = "assets/buildings/wood_camp.png",
    textureType = "single",
    objectType = "building",
    iconTexture = "icon_woodcamp",
    positionDiffX = -32,
    positionDiffY = 0,
    buildBlock = true,
    movingBlock = true,
    tileWidth = 2,
    tileHeight = 1,

    name = "Wood Camp",
    description = "A woodcutter's camp.\n",
    moneyCost = 0,
    woodCost = 3,
    stoneCost = 0,
    workerType = "woodcutter",

    init = function(building, owner)
        local worker = building:createWorker()

        local backToWork = TaskGoTo.new("Returning to the work", worker, building.entranceTile.centerPosition, "walk")
        backToWork:setBehaviourIfSuccess(function()
            worker:changeTask("findTree")
        end )

        backToWork:setBehaviourIfFail(function()
            worker:wait(2)
            worker:resetCurrentTask()
        end )

        local findTree = TaskGoTo.new("Finding the trees", worker, "tree", 5, "walk")
        findTree:setBehaviourIfSuccess(function()
            worker:changeTask("cutTree")
        end )

        findTree:setBehaviourIfFail(function()
            worker:wait(3)
            worker:resetCurrentTask()
        end )

        local cutTree = TaskGather.new("Cutting", worker, "tree", 3.0, true, "gather")
        cutTree:setBehaviourIfSuccess(function()
            worker:changeTask("bringWood")
        end )

        cutTree:setBehaviourIfFail(function()
            worker:wait(2)
            worker:changeTask("backToWork")
        end )

        local bringWood = TaskGoTo.new("Carrying the wood logs", worker, building.entranceTile.centerPosition, "walkWithStuff")
        bringWood:setBehaviourIfSuccess(function()
            worker:wait(2)
            worker:changeTask("bringPlanks")
        end )

        bringWood:setBehaviourIfFail(function()
            worker:wait(2)
            worker:resetCurrentTask()
        end )

        local bringPlanks = TaskGoTo.new("Taking wood planks to the stockpile", worker, owner.cityHall.entranceTile.centerPosition, "walkWithStuff")
        bringPlanks:setBehaviourIfSuccess(function()
            owner:addResource("wood", 10)
            owner:addResource("stone", 5) -- TODO: Debug
            worker:finishCurrentTask()

            if owner ~= nil then
                --messageLog.PushMessage("%s gathered %i wood and %i stone!", worker->getName().c_str(), woodCount, stoneCount)
            end
        end )

        bringPlanks:setBehaviourIfFail(function()
        worker:wait(2)
        worker:resetCurrentTask()
        end )

        bringPlanksFail = function()
            owner:addResource("wood", 10)
            owner:addResource("stone", 5) -- TODO: Debug
            worker:finishCurrentTask()
        end

        bringPlanks:setBehaviourIfSuccess(bringPlanksFail)

        worker:defineTaskGoTo("backToWork", backToWork)
        worker:defineTaskGoTo("findTree", findTree)
        worker:defineTaskGather("cutTree", cutTree)
        worker:defineTaskGoTo("bringWood", bringWood)
        worker:defineTaskGoTo("bringPlanks", bringPlanks)
        worker:changeTask("backToWork")
        end,

    update = function(building, worker, owner)
        if worker ~= nil and worker.isIdle then
            worker:changeTask("backToWork")
        end
    end,

    drawUi = function(building, worker, owner, window, layout)
        if worker ~= nil then
            UILabel(window, layout, "Worker: " .. worker.name, 1)

            if worker.isWaiting then
                UILabel(window, layout, "Current task: Idle (No trees nearby)", 1)
            else
                UILabel(window, layout, "Current task: " .. worker.currentTask.id, 1)
            end
        end

        local size = Vector2f.new(150.0, 25.0)
        if UIButton(window, size, layout, "Lua button test", nil, nil) == 2 then
            print("Button clicked")
        end
    end,

    onDestroy = function(object, owner)
    end
}