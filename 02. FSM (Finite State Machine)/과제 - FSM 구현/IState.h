#pragma once

class Agent;

class IState
{
public:
	virtual ~IState() = default;
	virtual void onEnter(Agent* agent) = 0;
	virtual void update(Agent* agent) = 0;
	virtual void onExit(Agent* agent) = 0;
};
