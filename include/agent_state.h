/**
 * Agent 状态枚举与当前状态
 */
#ifndef BLUE_DOG_AGENT_STATE_H
#define BLUE_DOG_AGENT_STATE_H

enum AgentState {
    IDLE,
    LISTENING,
    THINKING,
    SPEAKING,
    PLAYING_MUSIC,
    TELLING_STORY
};

extern enum AgentState currentState;

void setAgentState(AgentState s);

#endif /* BLUE_DOG_AGENT_STATE_H */
