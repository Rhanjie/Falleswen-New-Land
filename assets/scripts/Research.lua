Research = {
    stone_tools = {
        name = "Stone Tools",
        description = "Better workers' performance",
        type = "SUMMER",
        texture = "research_1",
        effect = function()
            -- TODO: Implement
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
        end
    },

    winter_is_coming = {
        name = "Winter is coming",
        description = "Survive the winter",
        type = "WINTER",
        texture = "research_3",
        parents = {"cultivation"},
        effect = function()
            -- TODO: Implement
        end
    }
}