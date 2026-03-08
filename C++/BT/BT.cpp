#include "BT.h"

#include <iostream>
#include <random>

BaseNode::BaseNode(std::string name) : name_(std::move(name)) {};
const std::string& BaseNode::get_Name() const { return name_; };

ControlNode::ControlNode(std::string name) : BaseNode(std::move(name)) {};
void ControlNode::addChild(std::unique_ptr<BaseNode> child){ children_.push_back(std::move(child)); };

Sequence::Sequence(std::string name) : ControlNode(std::move(name)) {}; 

NodeStatus Sequence::tick() {
    for(auto& child: children_){
        std::cout << "Ticked:" << child->get_Name() << std::endl;
        NodeStatus status = child->tick();
        if(status != NodeStatus::SUCCESS) return status;
    }
    return NodeStatus::SUCCESS;
}

ActionNode::ActionNode(std::string name) : BaseNode(std::move(name)) {};

NodeStatus ActionNode::tick(){
    std::cout << "Performing action: " << get_Name() << std::endl;
    int random = rand() % 3;
    NodeStatus status;
    
    // define some random action
    switch (random) {
        case 0: status = NodeStatus::SUCCESS; break;
        case 1: status = NodeStatus::RUNNING; break;
        case 2: status = NodeStatus::FAILURE; break;
        default: status = NodeStatus::SUCCESS;
    }
    
    std::cout << (status == SUCCESS ? "SUCCESS" : 
                  status == RUNNING ? "RUNNING" : "FAILURE") << std::endl;
    
    return status;
    
};