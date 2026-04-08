#pragma once
#include <chrono>

class TimeSystem {
public:
    TimeSystem();
    
    // 每一帧调用，计算流逝的时间
    void Update(); 
    
    // 判断是否达到了逻辑更新的间隔时间
    bool ShouldTickLogic(); 
    
    // 执行完一次逻辑后，扣除对应的时间
    void ConsumeTick(); 
    
    // 根据分数动态调整蛇的速度（随得分动态加速）
    void UpdateSpeed(int score); 

private:
    std::chrono::steady_clock::time_point lastTime;
    double accumulator;  // 累加器（毫秒）
    double tickInterval; // 当前逻辑更新的间隔（毫秒）
};
