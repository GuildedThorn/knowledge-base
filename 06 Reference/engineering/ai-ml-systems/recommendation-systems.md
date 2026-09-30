---
summary: "Recommendation systems rank items for users using signals, candidate generation, scoring, exploration, and feedback loops."
status: active
tags: [reference, engineering, ai, recommenders]
private: false
---

# Recommendation Systems

## Purpose

Recommendation systems rank items for users using signals, candidate generation, scoring, exploration, and feedback loops.

## Core Model

- Typical architecture separates candidate retrieval from ranking and re-ranking.
- Collaborative filtering, matrix factorization, embeddings, sequence models, and content features solve different cold-start and scale problems.
- Feedback loops can amplify popularity, bias, or stale behavior.

## Engineering Notes

- Measure business and user outcomes with offline and online metrics; click-through alone can degrade quality.
- Keep exploration, diversity, freshness, and safety constraints explicit.
- Audit training labels and negative sampling; implicit feedback is noisy.

## Sources

- Google Recommendations Systems guide - https://developers.google.com/machine-learning/recommendation
- Matrix factorization techniques for recommender systems - https://datajobs.com/data-science-repo/Recommender-Systems-[Netflix].pdf
- Microsoft Recommenders repo - https://github.com/recommenders-team/recommenders

## Related

- [[06 Reference/engineering/ai-ml-systems/ai-ml-systems-index|AI, ML, and Agent Systems - Index]]
- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[01 Maps/Reference Map]]
- [[01 Maps/Reference Map|06-reference]]
