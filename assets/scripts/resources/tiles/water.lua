water = {
    --colorBase = {116, 247, 250},
    positionDiffY = 3,
    textureType = "animation",
    synchronizedAnim = true,
    rows = 1,
    maxColumns = 4,
    animations = {idle = {0, 4, 0.6}},
    buildBlock = true,
	
	seasonVariants = {
        WINTER = {
            customTextureName = "water_winter";
			colorVariation = {20, 20, 20},
        },

        ANY = {
            colorVariation = {20, 20, 20},
        },
    },
}
