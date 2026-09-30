---
summary: "SRE, observability, alerting, traces, metrics, logs, incident management, capacity, and operations notes."
status: active
tags: [reference, engineering, sre, observability, index]
private: false
---

# Observability and SRE - Index

## Purpose

SRE, observability, alerting, traces, metrics, logs, incident management, capacity, and operations notes.

## Notes

- [[06 Reference/engineering/observability-sre/adaptive-concurrency-limits|Adaptive Concurrency Limits]] - Adaptive concurrency limits dynamically control in-flight work so services shed load before latency collapse and cascading failure.
- [[06 Reference/engineering/observability-sre/alerting-on-symptoms|Alerting on Symptoms]] - Good alerts fire on user-visible symptoms and actionable risk, not every internal cause or noisy metric threshold.
- [[06 Reference/engineering/observability-sre/capacity-planning-and-load-testing|Capacity Planning and Load Testing]] - Capacity planning estimates resource headroom and scaling limits; load testing verifies them under controlled workload models.
- [[06 Reference/engineering/observability-sre/chaos-engineering|Chaos Engineering]] - Chaos engineering tests system resilience by injecting controlled failure and validating that expected protections actually work.
- [[06 Reference/engineering/observability-sre/cloudflare-2019-waf-outage|Cloudflare 2019 WAF Outage]] - Cloudflare's 2019 WAF outage shows how unsafe regex, global rollout, and operational coupling can create a global CPU-exhaustion incident.
- [[06 Reference/engineering/observability-sre/distributed-tracing|Distributed Tracing]] - Distributed tracing follows a request across services using trace IDs, spans, timing, attributes, and context propagation.
- [[06 Reference/engineering/observability-sre/incident-management-and-postmortems|Incident Management and Postmortems]] - Incident management coordinates detection, roles, communication, mitigation, and learning without turning postmortems into blame sessions.
- [[06 Reference/engineering/observability-sre/logs-loki-and-structured-logging|Logs, Loki, and Structured Logging]] - Structured logs preserve event details for investigation while label/index choices determine cost and query performance.
- [[06 Reference/engineering/observability-sre/opentelemetry-collector|OpenTelemetry Collector]] - The OpenTelemetry Collector receives, processes, and exports telemetry, giving teams a vendor-neutral control point.
- [[06 Reference/engineering/observability-sre/metrics-prometheus|Prometheus Metrics]] - Prometheus collects time-series metrics through pull-based scraping, labels, PromQL, recording rules, and alerting rules.
- [[06 Reference/engineering/observability-sre/runbooks-and-oncall|Runbooks and On-Call Operations]] - Runbooks turn operational knowledge into executable diagnosis and mitigation steps for humans under time pressure.
- [[06 Reference/engineering/observability-sre/sli-slo-error-budgets|SLIs, SLOs, and Error Budgets]] - SRE uses service level indicators, objectives, and error budgets to connect reliability work to user-visible outcomes.
- [[06 Reference/engineering/observability-sre/timeouts-retries-backoff-jitter|Timeouts, Retries, Backoff, and Jitter]] - Timeouts, retries, exponential backoff, and jitter prevent small distributed-system failures from becoming synchronized overload.

## Related

- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[06 Reference/engineering/engineering-source-corpus|Engineering Source Corpus]]
- [[01 Maps/Reference Map]]
