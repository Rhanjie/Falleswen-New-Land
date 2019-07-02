woodCamp = {
    texture = "assets/buildings/wood_camp.png",
    textureType = "single",
    objectType = "building",
    iconTexture = "icon_woodcamp",
    positionDiffX = -32,
    positionDiffY = 0,
    buildBlock = "true",
    movingBlock = "true",
    tileWidth = 2,
    tileHeight = 1,
    useShadow = "true",

    name = "Wood Camp",
    description = "A woodcutter's camp.\n",
    moneyCost = 0,
    woodCost = 3,
    stoneCost = 0,
    workerType = "woodcutter",

    init = function(building, owner)
        print("\"updatePlayer\" activated!")
        local worker = building:createWorker();
        woodCamp:registerTasks(building, owner)

        local backToWork = TaskGoTo.new("Returning to the work", worker, building.entranceTile.centerPosition, "walk")
        backToWork:setBehaviourIfSuccess(function()
            worker:changeTask("findTree");
        end )

        backToWork:setBehaviourIfFail(function()
            worker:wait(2);
            worker:resetCurrentTask();
        end )

        local findTree = TaskGoTo.new("Finding the trees", worker, "tree", 5, "walk")
        findTree:setBehaviourIfSuccess(function()
            worker:changeTask("cutTree");
        end )

        findTree:setBehaviourIfFail(function()
            worker:wait(3);
            worker:resetCurrentTask();
        end )

        local cutTree = TaskGather.new("Cutting", worker, "tree", 3.0, true, "gather");
        cutTree:setBehaviourIfSuccess(function()
            worker:changeTask("bringWood");
        end )

        cutTree:setBehaviourIfFail(function()
            worker:wait(2);
            worker:changeTask("backToWork");
        end )

        local bringWood = TaskGoTo.new("Carrying the wood logs", worker, building.entranceTile.centerPosition, "walkWithStuff")
        bringWood:setBehaviourIfSuccess(function()
            worker:wait(2);
            worker:changeTask("bringPlanks");
        end )

        bringWood:setBehaviourIfFail(function()
            worker:wait(2);
            worker:resetCurrentTask();
        end )

        local bringPlanks = TaskGoTo.new("Taking wood planks to the stockpile", worker, owner.cityHall.entranceTile.centerPosition, "walkWithStuff")
        bringPlanks:setBehaviourIfSuccess(function()
            owner:addResource("wood", 10);
            owner:addResource("stone", 5); -- TODO: Debug
            worker:finishCurrentTask();

            if owner ~= nil then
                --messageLog.PushMessage("%s gathered %i wood and %i stone!", worker->getName().c_str(), woodCount, stoneCount);
            end
        end )

        bringPlanks:setBehaviourIfFail(function()
            worker:wait(2);
            worker:resetCurrentTask();
        end )

        worker:defineTaskGoTo("backToWork", backToWork)
        worker:defineTaskGoTo("findTree", findTree)
        worker:defineTaskGather("cutTree", cutTree)
        worker:defineTaskGoTo("bringWood", bringWood)
        worker:defineTaskGoTo("bringPlanks", bringPlanks)
        worker:changeTask("backToWork")
    end,

    registerTasks = function(building, worker, owner)
        print("\"registerTasks\" activated!")
    end,

    update = function(building, owner)
        if building.worker ~= nil and building.worker.isIdle then
            building.worker:changeTask("backToWork");
        end
    end,

    drawUi = function(building, owner)
        if building.worker ~= nil then
            building.furtherDesc = "\n\nWorker: " .. building.worker.name;

            if building.worker.isWaiting then
                building.furtherDesc = building.furtherDesc .. "\nCurrent task: Idle (No trees nearby)"
            else
                building.furtherDesc = building.furtherDesc .. "\nCurrent task: " .. building.worker.currentTask.id;
            end
        end

        --[[
        sf::Vector2f button_size = vec2(150.0f, 25.0f);
        layout->at.x = UIWindowGetCenter(window, button_size, layout->at.y).left;

        UILayout newLayout = UIInitLayout(vec2(layout->at.x, layout->at.y + 5), UILayout_Horizontal);
        UIImage(window, &newLayout, vec2(20.0f, 20.0f), ResourceManager::getTexture("woodcutter"));
        UILabel(window, &newLayout, worker->getName());

        UILabel(window, layout, taskInfo);
        UILabel(window, layout, "");

        if (UIButton(window, button_size, layout, "Dismiss Worker") == ButtonState::CLICKED) {
            owner->removeHuman(ownerId);
        }

        if (UIButton(window, button_size, layout, "Assign Worker") == ButtonState::CLICKED) {
            this->updatePlayer();
        }
        ]]
    end,

    onDestroy = function(owner)
        print("\"onDestroy\" activated!")
    end
}