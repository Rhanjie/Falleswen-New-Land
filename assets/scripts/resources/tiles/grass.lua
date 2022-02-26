grass = {
    colorReversed = true,
    colorHeightMultipler = 2.2,
    textureType = "multi",
    rows = 1,
    maxColumns = 3,

    seasonVariants = {
        SPRING = {
            colorBase = {105, 130, 45},
            colorMin = {60, 100, 30},
            colorMax = {160, 184, 65},
            colorVariation = {20, 20, 20},
        },

        SUMMER = {
            colorBase = {55, 125, 35},
            colorMin = {60, 130, 40},
            colorMax = {130, 204, 55},
            colorVariation = {20, 20, 20},
        },
		AUTUMN = {
            colorBase = {210, 105, 30},
            colorMin = {50, 120, 30},
            colorMax = {170, 234, 75},
            colorVariation = {70, 30, 10},
        },
		
        WINTER = {
            customTextureName = "grass_winter";
            colorBase = {255, 255, 255},
            colorVariation = {255, 255, 255},
        },
    },
}
