treeBig = {
    textureType = "multi",
    rows = 1,
    maxColumns = 4,
    positionDiffY = 4,
	
	buildBlock = true,
    movingBlock = true,
	tileWidth = 2,
    tileHeight = 2,

    objectType = "plant",
    growMinTime = 10,
    growMaxTime = 20,
    rotationSpeed = 2,
    rotationPower = 1.3,
    rotationRandomize = true,

    seasonVariants = {
		AUTUMN = {
            customTextureName = "treeBig_autumn";
            colorBase = {200, 50, 30},
			colorMin = {212, 91, 18},
			colorMax = {156, 39, 6},
            colorVariation = {50, 40, 10},
        },
        WINTER = {
            customTextureName = "treeBig_winter";
        },

        ANY = {
            colorVariation = {20, 20, 20},
        },
    },
}