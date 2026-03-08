#include "BT.h"

#include <iostream>

int main() {
    srand(time(0)); // seed for random number generator
    
    auto sequence = std::make_unique<Sequence>("RobotTask");
    sequence->addChild(std::make_unique<ActionNode>("OpenGripper"));
    sequence->addChild(std::make_unique<ActionNode>("MoveToObject"));
    sequence->addChild(std::make_unique<ActionNode>("CloseGripper"));
    sequence->addChild(std::make_unique<ActionNode>("LiftObject"));
    
    std::cout << "=== Executing Behavior Tree ===" << std::endl;
    NodeStatus result = sequence->tick();
    
    std::cout << "\n=== Final Result: " 
              << (result == SUCCESS ? "SUCCESS" : 
                  result == RUNNING ? "RUNNING" : "FAILURE") 
              << " ===" << std::endl;
    
    return 0;
}