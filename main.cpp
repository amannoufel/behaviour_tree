#include <iostream>
#include <string>
#include <behaviortree_cpp/bt_factory.h>
#include <behaviortree_cpp/action_node.h>

using namespace BT;

// --- Action Nodes ---

// Action: MoveTo
// Params: target (string)
class MoveTo : public SyncActionNode
{
public:
    MoveTo(const std::string& name, const NodeConfig& config)
        : SyncActionNode(name, config) {}

    static PortsList providedPorts()
    {
        return { InputPort<std::string>("target") };
    }

    NodeStatus tick() override
    {
        std::string target;
        if (!getInput("target", target)) {
            throw RuntimeError("Missing parameter [target]");
        }
        std::cout << "[Action] Moving towards: " << target << std::endl;
        return NodeStatus::SUCCESS;
    }
};

// Action: OpenDoor
// Params: door_name (string)
class OpenDoor : public SyncActionNode
{
public:
    OpenDoor(const std::string& name, const NodeConfig& config)
        : SyncActionNode(name, config) {}

    static PortsList providedPorts()
    {
        return { InputPort<std::string>("door_name") };
    }

    NodeStatus tick() override
    {
        std::string door_name;
        if (!getInput("door_name", door_name)) {
            throw RuntimeError("Missing parameter [door_name]");
        }
        std::cout << "[Action] Opening door: " << door_name << std::endl;
        return NodeStatus::SUCCESS;
    }
};

// Action: CloseDoor
// Params: door_name (string)
class CloseDoor : public SyncActionNode
{
public:
    CloseDoor(const std::string& name, const NodeConfig& config)
        : SyncActionNode(name, config) {}

    static PortsList providedPorts()
    {
        return { InputPort<std::string>("door_name") };
    }

    NodeStatus tick() override
    {
        std::string door_name;
        if (!getInput("door_name", door_name)) {
            throw RuntimeError("Missing parameter [door_name]");
        }
        std::cout << "[Action] Closing door: " << door_name << std::endl;
        return NodeStatus::SUCCESS;
    }
};

// Simple Actions without parameters
class EnterRoom : public SyncActionNode
{
public:
    EnterRoom(const std::string& name) : SyncActionNode(name, {}) {}
    NodeStatus tick() override
    {
        std::cout << "[Action] Entering the room" << std::endl;
        return NodeStatus::SUCCESS;
    }
};

class ExitRoom : public SyncActionNode
{
public:
    ExitRoom(const std::string& name) : SyncActionNode(name, {}) {}
    NodeStatus tick() override
    {
        std::cout << "[Action] Exiting the room" << std::endl;
        return NodeStatus::SUCCESS;
    }
};

class FindApple : public SyncActionNode
{
public:
    FindApple(const std::string& name) : SyncActionNode(name, {}) {}
    NodeStatus tick() override
    {
        std::cout << "[Action] Finding the apple" << std::endl;
        return NodeStatus::SUCCESS;
    }
};

class PickApple : public SyncActionNode
{
public:
    PickApple(const std::string& name) : SyncActionNode(name, {}) {}
    NodeStatus tick() override
    {
        std::cout << "[Action] Picking the apple" << std::endl;
        return NodeStatus::SUCCESS;
    }
};

// --- Condition Nodes ---

// Condition: IsDoorClosed
// Params: door_name (string)
// Logic: For simulation, we'll assume the door is initially CLOSED to trigger the "Open" action.
class IsDoorClosed : public SyncActionNode
{
public:
    IsDoorClosed(const std::string& name, const NodeConfig& config)
        : SyncActionNode(name, config) {}

    static PortsList providedPorts()
    {
        return { InputPort<std::string>("door_name") };
    }

    NodeStatus tick() override
    {
        std::string door_name;
        if (!getInput("door_name", door_name)) {
            throw RuntimeError("Missing parameter [door_name]");
        }
        
        // Simulation logic:
        // In a real robot, this would check sensors.
        // Here, we return SUCCESS (True) to simulate that the door is closed,
        // forcing the robot to open it.
        std::cout << "[Condition] Is " << door_name << " closed? -> YES (Simulated)" << std::endl;
        return NodeStatus::SUCCESS; 
    }
};


int main()
{
    BehaviorTreeFactory factory;

    // Register Nodes
    factory.registerNodeType<MoveTo>("MoveTo");
    factory.registerNodeType<OpenDoor>("OpenDoor");
    factory.registerNodeType<CloseDoor>("CloseDoor");
    factory.registerNodeType<EnterRoom>("EnterRoom");
    factory.registerNodeType<ExitRoom>("ExitRoom");
    factory.registerNodeType<FindApple>("FindApple");
    factory.registerNodeType<PickApple>("PickApple");
    factory.registerNodeType<IsDoorClosed>("IsDoorClosed");

    // Load Tree
    try {
        auto tree = factory.createTreeFromFile("./tree.xml");
        
        std::cout << "--- Starting Robot Task ---" << std::endl;
        tree.tickWhileRunning();
        std::cout << "--- Task Complete ---" << std::endl;
    }
    catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}
