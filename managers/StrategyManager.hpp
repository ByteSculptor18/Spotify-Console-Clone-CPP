#pragma once
#include "../strategies/Strategy.hpp" // ✅ FIX: Include Strategies, NOT Devices
#include "../enums/PlayStrategyType.hpp"

class StrategyManager {
    static StrategyManager* instance;
    
    // These pointers require the classes defined in Strategies.hpp
    SequentialStrategy* seq;
    RandomStrategy* rnd;
    CustomQueueStrategy* cus;

    StrategyManager() {
        seq = new SequentialStrategy();
        rnd = new RandomStrategy();
        cus = new CustomQueueStrategy();
    }

public:
    static StrategyManager* getInstance() { 
        if(!instance) instance = new StrategyManager(); 
        return instance; 
    }
    
    PlayStrategy* get(PlayStrategyType t) {
        if(t == PlayStrategyType::RANDOM) return rnd;
        if(t == PlayStrategyType::CUSTOM_QUEUE) return cus;
        return seq;
    }
};