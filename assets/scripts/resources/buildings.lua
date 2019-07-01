buildings = {
    cityHall = {
        texture = "assets/buildings/city_hall.png",
        textureType = "single",
        objectType = "building",
        iconTexture = "icon_cityhall",
        positionDiffY = 5,
        buildBlock = "true",
        movingBlock = "true",
        tileWidth = 2,
        tileHeight = 2,
        useShadow = "true",

        name = "City Hall",
        description = "A heart of the entire city.",
        moneyCost = 0,
        woodCost = 0,
        stoneCost = 0,

        init = function(building, owner)
            print("\"updatePlayer\" activated!")

            owner:addMaxPeople(5);
            owner:addBasicBuildings()
        end,

        update = function(building, worker, owner)
            --[[
            float multiplier = normalMultiplier;
            /*if(isWinter() == true)
                multiplier = winterMultiplier;*/

            if (foodClock.getElapsedTime().asSeconds() >= 10 * multiplier * (1.0f / owner->getPeople())) {
                if (this->getResource("food") > 0)
                    this->addResource("food", -1);

                //else GAME OVER

                foodClock.restart();
            }

            if (clock.getElapsedTime().asSeconds() >= 1) {
                if(owner->getPeople() < owner->getMaxPeople()) {
                    owner->addPeople(1);

                    clock.restart();
                }
            }
            --]]
        end,

        drawUi = function(building, owner)
            --[[
            sf::Vector2f button_size = vec2(150.0f, 25.0f);
            layout->at.x = UIWindowGetCenter(window, button_size, layout->at.y).left;

            if (UIButton(window, button_size, layout, "Add Money") == ButtonState::CLICKED) {
                this->addMoney(100);
            }

            UIButton(window, button_size, layout, "Button2");
            UIButton(window, button_size, layout, "Button3");
            --]]
        end,

        onDestroy = function(owner)
            print("\"onDestroy\" activated!")

            -- GAME END
        end
    },

    house = {
        texture = "assets/buildings/house.png",
        textureType = "multi",
        rows = 1,
        maxColumns = 2,
        objectType = "building",
        iconTexture = "icon_house",
        positionDiffY = 14,
        buildBlock = "true",
        movingBlock = "true",
        tileWidth = 1,
        tileHeight = 1,
        useShadow = "true",

        name = "House",
        description = "House for your people. Can accommodate five men.",
        moneyCost = 0,
        woodCost = 5,
        stoneCost = 2,

        init = function(building, owner)
            print("\"updatePlayer\" activated!")

            owner:addMaxPeople(5)
        end,

        update = function(building, worker, owner)

        end,

        drawUi = function(building, owner)

        end,

        onDestroy = function(owner)
            print("\"onDestroy\" activated!")

            owner:addMaxPeople(-5);
        end
    },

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
            buildings.woodCamp:registerTasks(building, owner)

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
        end,

        onDestroy = function(owner)
            print("\"onDestroy\" activated!")
        end
    },

    farm = {
        texture = "assets/buildings/farm.png",
        textureType = "single",
        objectType = "building",
        iconTexture = "icon_farm",
        positionDiffY = 14,
        buildBlock = "true",
        movingBlock = "true",
        tileWidth = 1,
        tileHeight = 1,
        useShadow = "true",

        name = "Farm",
        description = "A wheat farm.",
        cost = 0,
        buildTime = 0,
        hp = 1000,
        workerType = "farmer",

        init = function(building, owner)
            print("\"updatePlayer\" activated!")
            buildings.farm:registerTasks(owner)
        end,

        update = function(building, worker, owner)
        end,

        registerTasks = function(building, worker, owner)
            print("\"registerTasks\" activated!")
        end,

        drawUi = function(building, owner)

        end,

        onDestroy = function(owner)
            print("\"onDestroy\" activated!")
        end
    }
}