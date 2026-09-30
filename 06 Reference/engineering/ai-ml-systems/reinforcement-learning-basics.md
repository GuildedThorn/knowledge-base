---
summary: "Reinforcement learning trains agents to choose actions in environments by optimizing expected reward over time."
status: active
tags: [reference, engineering, ai, reinforcement-learning]
private: false
---

# Reinforcement Learning Basics

## Purpose

Reinforcement learning trains agents to choose actions in environments by optimizing expected reward over time.

## Core Model

- Core concepts include state, action, reward, policy, value function, environment, episode, exploration, and discounting.
- Model-free methods learn from experience; model-based methods use or learn environment dynamics.
- RL is sample-hungry and reward design can produce unintended behavior.

## Engineering Notes

- Use RL when sequential decision-making and feedback are central; supervised or planning methods may be simpler.
- Simulators need realism and domain randomization if policies transfer to real systems.
- Monitor safety constraints and reward hacking explicitly.

## Sources

- Sutton and Barto - Reinforcement Learning - http://incompleteideas.net/book/the-book-2nd.html
- OpenAI Spinning Up - https://spinningup.openai.com/en/latest/
- Gymnasium documentation - https://gymnasium.farama.org/

## Related

- [[06 Reference/engineering/ai-ml-systems/ai-ml-systems-index|AI, ML, and Agent Systems - Index]]
- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[01 Maps/Reference Map]]
- [[01 Maps/Reference Map|06-reference]]
