#include "TimeSystem.h"

TimeSystem::TimeSystem() {
    lastTime = std::chrono::steady_clock::now();
    accumulator = 0.0;
    tickInterval = 150.0; // 初始速度：每 150 毫秒走一步（比较慢）
}

void TimeSystem::Update() {
    auto currentTime = std::chrono::steady_clock::now();
    // 计算上一帧到这一帧经过了多少毫秒
    std::chrono::duration<double, std::milli> elapsed = currentTime - lastTime;
    lastTime = currentTime;
    
    accumulator += elapsed.count(); // 把流逝的时间累加起来
}

bool TimeSystem::ShouldTickLogic() {
    return accumulator >= tickInterval;
}

void TimeSystem::ConsumeTick() {
    accumulator -= tickInterval;
}

void TimeSystem::UpdateSpeed(int score) {
    // 【动态加速机制】：每得 10 分，间隔减少 10 毫秒（速度变快）
    // 起步是 150ms，最低不低于 50ms（极限速度）
    double newInterval = 150.0 - (score * 1.0);
    if (newInterval < 50.0) {
        newInterval = 50.0;
    }
    tickInterval = newInterval;
}
