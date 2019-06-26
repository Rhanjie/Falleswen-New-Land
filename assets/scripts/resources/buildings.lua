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

        drawUi = function(owner)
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

        drawUi = function(owner)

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

            --local backToWork = TaskGoTo.new("Returning to the work", worker, "tree", 5, "idle")
            local backToWork = TaskGoTo.new("Returning to the work", worker, building.entranceTile.centerPosition, "walk")
            worker:defineTask("backToWork", backToWork)
            worker:changeTask("backToWork")
        end,

        registerTasks = function(building, worker, owner)
            print("\"registerTasks\" activated!")

            --if not worker == nil then
            --local backToWork = TaskGoTo.new("Returning to the work", worker, "tree", 5, "idle")
            --worker:defineTask("backToWork", backToWork)
            --worker:changeTask("backToWork")
            --end

            --local backToWork = TaskGoTo.new("Returning to the work", worker, building:getEntranceTile():getCenterPosition(), "idle")
            --local backToWork = TaskGoTo.new() --            <- here it's ok
            --worker:defineTask("backToWork", backToWork) --  <- here not
            --worker:changeTask("backToWork");
            --worker:changeTask("test")
            --[[
            backToWork = TaskGoTo.new("Returning to the work", worker, building:getEntranceTile():getCenterPosition());
            Task* backToWork = new TaskGoTo("Returning to the work", worker, this->getEntranceTile()->getCenterPosition());
            backToWork->setBehaviourIfSuccess([this]() -> void {
                worker->changeTask("findTree");
            });

            backToWork->setBehaviourIfFail([this]() -> void {
                worker->wait(2);

                worker->resetCurrentTask();
            });
            worker:defineTask("backToWork", backToWork);
            ]]
        end,

        update = function(building, worker, owner)
            if worker == nil then
                building.furtherDesc = "\n\nCollected woods: " .. tostring(building.occupiedSpace) .. "/" .. tostring(building.capacity);

            else
                building.furtherDesc = "\n\nCollected woods: " .. tostring(building.occupiedSpace) .. "/" .. tostring(building.capacity) .. "\nWorker: " .. worker.name;

                if worker.isIdle then
                    worker:changeTask("backToWork");

                    --[[ DEBUG ]]
                    --local backToWork = TaskGoTo.new("Returning to the work", worker, building:getEntranceTile():getCenterPosition(), "idle")
                    --[[local backToWork = TaskGoTo.new("Returning to the work", worker, "tree", 5, "idle")
                    worker:defineTask("backToWork", backToWork)
                    worker:changeTask("backToWork")]]
                end
            end
        end,

        drawUi = function(owner)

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

        drawUi = function(owner)

        end,

        onDestroy = function(owner)
            print("\"onDestroy\" activated!")
        end
    }
}