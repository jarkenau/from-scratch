#include "BT.h"

#include <iostream>

// Simple action that writes to blackboard
class WriteAction : public ActionNode {
public:
    WriteAction() : ActionNode("Write") {}
    NodeStatus tick() override {
        blackboard_->set("test", 123);
        std::cout << "Wrote 123 to blackboard" << std::endl;
        return NodeStatus::SUCCESS;
    }
};

// Simple action that reads from blackboard
class ReadAction : public ActionNode {
public:
    ReadAction() : ActionNode("Read") {}
    NodeStatus tick() override {
        int val = blackboard_->get<int>("test");
        std::cout << "Read from blackboard: " << val << std::endl;
        return NodeStatus::SUCCESS;
    }
};

int main() {
    
    auto root = std::make_unique<Sequence>("Root Sequence");
    root->addChild(std::make_unique<WriteAction>());
    root->addChild(std::make_unique<ReadAction>());

    BehaviourTree tree(std::move(root));
    tree.tick();
    
    return 0;
}