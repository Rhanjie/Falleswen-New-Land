grass = {
    customTextureName = "grass",
    
    colorReversed = true,
    colorHeightMultipler = 2.2,
    textureType = "multi",
    rows = 1,
    maxColumns = 3,

    seasonVariants = {
        AUTUMN = {
            customTextureName = "grass_winter";
            colorBase = {5, 200, 5},
            colorVariation = {0, 0, 0},
        },

        ANY = {
            customTextureName = "grass";
            colorBase = {55, 125, 35},
            colorMin = {60, 130, 40},
            colorMax = {130, 204, 55},
            colorVariation = {20, 20, 20},
        },
    },
}
