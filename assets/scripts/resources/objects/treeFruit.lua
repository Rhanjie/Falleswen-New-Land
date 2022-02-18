treeFruit = {
    textureType = "multi",
    rows = 2,
    maxColumns = 4,
    positionDiffY = 4,

    objectType = "plant",
    growMinTime = 10,
    growMaxTime = 20,
    rotationSpeed = 2,
    rotationPower = 1.2,
    rotationRandomize = true,

    buildBlock = true,
    movingBlock = true,

    seasonVariants = {
		SPRING = {
            customTextureName = "treeFruit_spring";
            colorVariation = {20, 20, 20},
        },
		SUMMER = {
            customTextureName = "treeFruit_summer";
            colorVariation = {30, 30, 30},
        },
		AUTUMN = {
            customTextureName = "treeFruit_autumn";
			colorBase = {170, 70, 10},
            colorVariation = {50, 20, 2},
        },
        WINTER = {
            customTextureName = "treeFruit_winter";
			colorVariation = {10, 10, 10},
        },
    },
}