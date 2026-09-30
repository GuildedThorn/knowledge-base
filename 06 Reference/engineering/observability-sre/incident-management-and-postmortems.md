---
summary: "Incident management coordinates detection, roles, communication, mitigation, and learning without turning postmortems into blame sessions."
status: active
tags: [reference, engineering, sre, incidents]
private: false
---

# Incident Management and Postmortems

## Purpose

Incident management coordinates detection, roles, communication, mitigation, and learning without turning postmortems into blame sessions.

## Core Model

- Incident roles usually include incident commander, operations/technical leads, communications, and scribe.
- Timeline quality determines whether follow-up work addresses real causes or vague memories.
- Blameless postmortems focus on system conditions and decision context, not personal fault.

## Engineering Notes

- Declare incidents early when coordination cost is lower than confusion cost.
- Keep status updates factual: impact, mitigation, ETA if known, next update time.
- Track action items to closure; postmortems without ownership become theater.

## Sources

- Google SRE Book - Postmortem culture - https://sre.google/sre-book/postmortem-culture/
- Atlassian incident management handbook - https://www.atlassian.com/incident-management/handbook
- PagerDuty incident response docs - https://response.pagerduty.com/

## Related

- [[06 Reference/engineering/observability-sre/observability-sre-index|Observability and SRE - Index]]
- [[06 Reference/Engineering Research Library|Engineering Research Library]]
- [[01 Maps/Reference Map]]
- [[01 Maps/Reference Map|06-reference]]
