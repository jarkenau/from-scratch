#ifndef BT_H
#define BT_H

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <any>

enum class NodeStatus {SUCCESS, FAILURE, RUNNING};

class Blackboard {
public:
    template<typename T>
    void set(const std::string& key, const T& val){ data_[key] = val; }

    template<typename T>
    const T& get(const std::string& key) const { 
        return std::any_cast<T>(data_.at(key));
    }
private:
    std::unordered_map<std::string, std::any> data_;
};

class BaseNode {
public:
    virtual ~BaseNode() = default;
    virtual NodeStatus tick() = 0;
    const std::string& getName() const;
    virtual void setBlackboard(Blackboard* bb);
protected:
    BaseNode(std::string name);
    Blackboard* blackboard_;
private:
    std::string name_;
};

class ControlNode : public BaseNode {
protected:
    std::vector<std::unique_ptr<BaseNode>> children_;
public:
    virtual NodeStatus tick() override = 0;
    ControlNode(std::string name);
    void addChild(std::unique_ptr<BaseNode> child);
    void setBlackboard(Blackboard* bb) override;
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

class BehaviourTree {
private:
    std::unique_ptr<BaseNode> root_;
    Blackboard blackboard_;
public:
    BehaviourTree(std::unique_ptr<BaseNode> root);
    NodeStatus tick();
};

#endif // BT_H