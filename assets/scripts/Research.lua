research = {
    stone_tools = {
        name = "Stone Tools",
        description = "Better workers' performance",
        type = "BOTH",
        texture = "research_1",
        effect = function()
            -- TODO: Implement
            print("\"" .. research.stone_tools.name .. "\" activated!")
        end
    },

    cultivation = {
        name = "Cultivation",
        description = "New building - farms",
        type = "SUMMER",
        texture = "research_2",
        parents = {"stone_tools"},
        effect = function()
            -- TODO: Implement
            print("\"Cultivation\" activated!")
        end
    },

    fire = {
        name = "Fire",
        description = "Survive the winter",
        type = "WINTER",
        texture = "research_3",
        parents = {"cultivation"},
        effect = function()
            -- TODO: Implement
            print("\"Fire\" activated!")
        end
    },

    cooking = {
        name = "Cooking",
        description = "Reduce the speed of consuming food",
        type = "BOTH",
        texture = "research_1",
        parents = {"stone_tools", "fire"},
        effect = function()
            -- TODO: Implement
            print("\"Cooking\" activated!")
        end
    },

    beds = {
        name = "Beds",
        description = "Improve the performance of all types of workers",
        type = "BOTH",
        texture = "research_2",
        parents = {"fire"},
        effect = function()
            -- TODO: Implement
            print("\"Beds\" activated!")
        end
    },

    test = {
        name = "xdddd",
        description = "Improve the performance of all types of workers",
        type = "BOTH",
        texture = "research_3",
        parents = {"fire"},
        effect = function()
            -- TODO: Implement
            print("\"Beds\" activated!")
        end
    },

    test2 = {
        name = "xdddd",
        description = "Improve the performance of all types of workers",
        type = "BOTH",
        texture = "research_1",
        parents = {"beds"},
        effect = function()
            -- TODO: Implement
            print("\"Beds\" activated!")
        end
    }
}