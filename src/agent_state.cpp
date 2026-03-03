#include "agent_state.h"

enum AgentState currentState = IDLE;

void setAgentState(AgentState s) {
    currentState = s;
}
