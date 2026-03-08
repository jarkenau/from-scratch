#include "BT.h"

#include <iostream>
#include <random>

BaseNode::BaseNode(std::string name) : name_(std::move(name)), blackboard_{nullptr} {}
const std::string& BaseNode::getName() const { return name_; }
void BaseNode::setBlackboard(Blackboard* bb) { blackboard_ = bb; }

ControlNode::ControlNode(std::string name) : BaseNode(std::move(name)) {};
void ControlNode::addChild(std::unique_ptr<BaseNode> child){ children_.push_back(std::move(child)); }
void ControlNode::setBlackboard(Blackboard* bb) {
    for(auto& child: children_){
        child->setBlackboard(bb);
    }
}

Sequence::Sequence(std::string name) : ControlNode(std::move(name)) {}

NodeStatus Sequence::tick(){
    for(auto& child: children_){
        std::cout << "Ticked:" << child->getName() << std::endl;
        NodeStatus status = child->tick();
        if(status != NodeStatus::SUCCESS) return status;
    }
    return NodeStatus::SUCCESS;
}

ActionNode::ActionNode(std::string name) : BaseNode(std::move(name)) {}

NodeStatus ActionNode::tick(){
    std::cout << "Performing action: " << getName() << std::endl;
    
    // Check if we can access the blackboard
    if (blackboard_) {
        std::cout << "  (Blackboard is available)" << std::endl;
    }
    
    int random = rand() % 3;
    NodeStatus status;
    
    // define some random action
    switch (random) {
        case 0: status = NodeStatus::SUCCESS; break;
        case 1: status = NodeStatus::RUNNING; break;
        case 2: status = NodeStatus::FAILURE; break;
        default: status = NodeStatus::SUCCESS;
    }
    
    std::cout << (status == NodeStatus::SUCCESS ? "SUCCESS" : 
                  status == NodeStatus::RUNNING ? "RUNNING" : "FAILURE") << std::endl;
    
    return status;
}

BehaviourTree::BehaviourTree(std::unique_ptr<BaseNode> root) : root_(std::move(root)) {
    root_->setBlackboard(&blackboard_);
}

NodeStatus BehaviourTree::tick(){ return root_->tick(); }