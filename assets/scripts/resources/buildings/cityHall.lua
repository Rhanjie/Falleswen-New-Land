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
}
