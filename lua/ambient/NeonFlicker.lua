global *

local NeonFlicker = {}

function NeonFlicker:init()
    self.timer = 0.0
    self.neonEntity = nil
    self.coolerLight = nil
    RegisterEngineEvent(self, "onUpdate")
end

function NeonFlicker:onUpdate()
    if not self.scene or not Engine.isSceneRunning(self.scene) then return end
    local dt = Engine.deltatime
    self.timer = self.timer + dt

    if not self.neonEntity then
        local e = self.scene:findEntity("PropNeonSign")
        if e ~= NULL_ENTITY then self.neonEntity = e end
    end
    if not self.coolerLight then
        local e = self.scene:findEntity("LightCoolerGlow")
        if e ~= NULL_ENTITY then self.coolerLight = e end
    end

    -- Subtle electrical buzz pulse on exterior neon & cooler glow
    local buzz = math.sin(self.timer * 19.0) * math.sin(self.timer * 3.7)
    if self.neonEntity and self.scene:isEntityCreated(self.neonEntity) then
        local spr = Sprite(self.scene, self.neonEntity)
        if buzz < -0.82 then
            spr:setFrame(0)
        else
            spr:setFrame(1)
        end
    end

    if self.coolerLight and self.scene:isEntityCreated(self.coolerLight) then
        local light = Light2D(self.scene, self.coolerLight)
        light.intensity = 0.80 + 0.08 * math.sin(self.timer * 8.5)
    end
end

return NeonFlicker
