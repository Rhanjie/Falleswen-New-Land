research = {
    stone_tools = {
        name = "Stone Tools",
        description = "Better workers' performance",
        type = "BOTH",
        texture = "research_1",
        effect = function(playerData)
            print("\"" .. research.stone_tools.name .. "\" activated!")

            playerData.cityHall.money = 12345
            playerData:updateEfficiency("woodcamp", 10)
        end
    },

    cultivation = {
        name = "Cultivation",
        description = "New building - farms",
        type = "SUMMER",
        texture = "research_2",
        parents = {"stone_tools"},
        effect = function(playerData)
            print("\"Cultivation\" activated!")

            playerData:addNewBuilding("farm")
        end
    },

    fertilizer = {
        name = "Fertilizer",
        description = "Farms are 10% more efficient",
        type = "SUMMER",
        texture = "research_2",
        parents = {"cultivation"},
        effect = function(playerData)
            print("\"Fertilizer\" activated!")

            playerData:updateEfficiency("farm", 200)
        end
    },

    fire = {
        name = "Fire",
        description = "Survive the winter",
        type = "WINTER",
        texture = "research_3",
        parents = {"stone_tools"},
        effect = function(playerData)
            print("\"Fire\" activated!")

            -- TODO: Implement
            -- If winter, 100% higher demand for food
        end
    },

    storing_up = {
        name = "Storing Up",
        description = "Reduce the speed of consuming food",
        type = "WINTER",
        texture = "research_3",
        parents = {"fire"},
        effect = function(playerData)
            print("\"Storing Up\" activated!")

            -- TODO: Implement
            -- Reduce food consuming speed by 10%
            -- playerData:modifyFoodConsuming(-10);
            playerData:addNewBuilding("stockpile")
        end
    },

    antiquity = {
        name = "Antiquity",
        description = "New age - new buildings appearance",
        type = "BOTH",
        texture = "research_1",
        parents = {"storing_up", "fertilizer"},
        effect = function(playerData)
            -- TODO: Implement
            print("\"Antiquity\" activated!")

            playerData:levelUpBuildings("")
        end
    }
}