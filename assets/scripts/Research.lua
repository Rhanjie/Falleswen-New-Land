research = {
    stone_tools = {
        name = "Stone Tools",
        description = "Better workers' performance",
        type = "BOTH",
        texture = "research_1",
        effect = function(playerData)
            print("\"" .. research.stone_tools.name .. "\" activated!")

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
            playerData:addNewBuilding("farmland")
        end
    },

    fertilizer = {
        name = "Fertilizer",
        description = "Farms are 20% more efficient",
        type = "SUMMER",
        texture = "research_2",
        parents = {"cultivation"},
        effect = function(playerData)
            print("\"Fertilizer\" activated!")

            playerData:updateEfficiency("farm", 20)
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

            playerData.cityHall:modifyFoodConsumingInWinter(80)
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

            playerData.cityHall:modifyFoodConsuming(10)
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
            print("\"Antiquity\" activated!")

            playerData:levelUpBuildings("")
        end
    },

    currency = {
        name = "Currency",
        description = "Discover money and the way of trading using currency",
        type = "BOTH",
        texture = "research_1",
        parents = {"antiquity"},
        effect = function(playerData)
            print("\"Currency\" activated!")

            -- playerData.addMaterial("money")
            playerData.money = 1000
        end
    }
}