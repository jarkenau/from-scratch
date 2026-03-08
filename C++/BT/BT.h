#ifndef BT_H
#define BT_H

#include <string>
#include <vector>
#include <memory>

enum NodeStatus {SUCCESS, FAILURE, RUNNING};

class BaseNode {
public:
    virtual ~BaseNode() = default;

    virtual NodeStatus tick() = 0;
    const std::string& get_Name() const;
protected:
    BaseNode(std::string name);
private:
    std::string name_;
};

class ControlNode : public BaseNode {
protected:
    std::vector<std::unique_ptr<BaseNode>> children_;
public:
    virtual NodeStatus tick() = 0;
    ControlNode(std::string name);
    void addChild(std::unique_ptr<BaseNode> child);
};

class Sequence : public ControlNode {
public:
    Sequence(std::string name);
    NodeStatus tick() override;
};

class ActionNode : public BaseNode {
public:
    ActionNode(std::string name);
    NodeStatus tick() override;
};

#endif // BT_H