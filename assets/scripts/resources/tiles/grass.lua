grass = {
    colorReversed = true,
    colorHeightMultipler = 2.2,
    textureType = "multi",
    rows = 1,
    maxColumns = 3,

    seasonVariants = {
		AUTUMN = {
            colorBase = {152, 150, 77},
            colorMin = {50, 130, 30},
            colorMax = {160, 224, 65},
            colorVariation = {60, 30, 10},
        },
		
        WINTER = {
            customTextureName = "grass_winter";
            colorBase = {255, 255, 255},
            colorVariation = {255, 255, 255},
        },

        ANY = {
            colorBase = {55, 125, 35},
            colorMin = {60, 130, 40},
            colorMax = {130, 204, 55},
            colorVariation = {20, 20, 20},
        },
    },
}
