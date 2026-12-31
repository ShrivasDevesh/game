global *

local WallClockLogic = {}

function WallClockLogic:init()
    self.timer = 0.0
    self.clockEntity = nil
    RegisterEngineEvent(self, "onUpdate")
end

function WallClockLogic:onUpdate()
    if not self.scene or not Engine.isSceneRunning(self.scene) then return end
    self.timer = self.timer + Engine.deltatime

    if not self.clockEntity then
        local e = self.scene:findEntity("PropWallClock")
        if e ~= NULL_ENTITY then self.clockEntity = e end
    end

    if self.clockEntity and self.scene:isEntityCreated(self.clockEntity) then
        -- Gentle ominous tick pulse on wall clock once per second
        local sec = math.floor(self.timer)
        local frac = self.timer - sec
        local pulse = (frac < 0.08) and 1.04 or 1.0
        local obj = Object(self.scene, self.clockEntity)
        obj.scale = Vector3(pulse, pulse, 1.0)
    end
end

return WallClockLogic
