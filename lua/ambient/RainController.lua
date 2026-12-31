global *

local RainController = {}

function RainController:init()
    self.drops = {}
    self.spawnDone = false
    RegisterEngineEvent(self, "onUpdate")
end

function RainController:spawnDrops()
    if self.spawnDone or not self.scene then return end
    self.spawnDone = true

    local dropCount = 46
    for i = 1, dropCount do
        local spr = Sprite(self.scene)
        spr.entityOwned = false
        spr.name = "RainDrop_" .. tostring(i)
        spr:setTexture("sprites/prop_rain_drop.png")
        spr:setSize(3, 16)
        spr.pivotPreset = PivotPreset.CENTER
        spr.receiveLights = false
        spr.castShadows = false

        local x = ((i * 73) % 1060) + 10
        local y = ((i * 137) % 360)
        local speed = 340 + ((i * 29) % 120)
        spr.position = Vector3(x, y, -4.2)

        table.insert(self.drops, {
            entity = spr.entity,
            x = x,
            y = y,
            speed = speed,
            wind = -48
        })
    end
end

function RainController:onUpdate()
    if not self.scene or not Engine.isSceneRunning(self.scene) then return end
    if not self.spawnDone then
        self:spawnDrops()
    end

    local dt = Engine.deltatime
    for _, d in ipairs(self.drops) do
        if self.scene:isEntityCreated(d.entity) then
            d.y = d.y - d.speed * dt
            d.x = d.x + d.wind * dt
            if d.y < -20 then
                d.y = 375
            end
            if d.x < 0 then
                d.x = d.x + 1060
            elseif d.x > 1060 then
                d.x = d.x - 1060
            end
            local obj = Object(self.scene, d.entity)
            obj.position = Vector3(d.x, d.y, -4.2)
        end
    end
end

return RainController
