farmland = {
    texture = "assets/plants/farmland.png",
    textureType = "multi",
    iconTexture = "icon_farmland",
    rows = 1,
    maxColumns = 4,
    positionDiffY = 14,
    colorVariation = {35, 35, 35},

    objectType = "plant",
    growMinTime = 10,
    growMaxTime = 20,
    rotationSpeed = 3,
    rotationPower = 1.5,
    rotationRandomize = false,

    buildBlock = false,
    useShadow = false,

    defaultRed = 0,
    defaultGreen = 0,
    defaultBlue = 0,

    init = function(object)
        local tile = object.lowestTile

        if tile ~= nil then
            local r = 114 + math.random(-5, 5)
            local g = 61  + math.random(-3, 7)
            local b = 30  + math.random(-10, 7)

            farmland.defaultRed     = tile.red
            farmland.defaultGreen   = tile.green
            farmland.defaultBlue    = tile.blue

            tile:setColor(r, g, b)
        end
    end,

    onDestroy = function(object)
        local tile = object.tilesUnder[0]

        if tile ~= nil then
            tile:setColor(farmland.defaultRed, farmland.defaultGreen, farmland.defaultBlue)
        end
    end
}