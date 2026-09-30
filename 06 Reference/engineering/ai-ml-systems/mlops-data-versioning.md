---
summary: "MLOps coordinates datasets, features, training code, model artifacts, evaluation, deployment, monitoring, and rollback."
status: active
tags: [reference, engineering, ai, mlops]
private: false
---

# MLOps and Data Versioning

## Purpose

MLOps coordinates datasets, features, training code, model artifacts, evaluation, deployment, monitoring, and rollback.

## Core Model

- Model behavior depends on data, code, parameters, random seeds, environment, and serving stack.
- Data versioning and lineage make model changes auditable and reproducible.
- Model monitoring tracks drift, quality, latency, cost, and safety signals after deployment.

## Engineering Notes

- Version datasets and prompts with the model artifacts they produced.
- Treat training and inference environments as deployment artifacts, not notebook state.
- Keep rollback paths for model, prompt, index, and feature-pipeline changes.

## Sources

- Google - Rules of Machine Learning - https://developers.google.com/machine-learning/guides/rules-of-ml
- MLflow documentation - https://mlflow.org/docs/latest/index.html
- DVC documentation - https://dvc.org/doc

## Related

- [[06 Reference/engineering/ai-ml-systems/ai-ml-systems-index|AI, ML, and Agent Systems - Index]]
- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[01 Maps/Reference Map]]
- [[01 Maps/Reference Map|06-reference]]
