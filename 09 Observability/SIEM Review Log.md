---
summary: Chronological SIEM/SOC review log and alert review notes.
status: active
tags: [observability, siem, log]
---

## Purpose

Append-only log of the scheduled SIEM review passes. A systemd user timer on the workstation (`siem-review.timer`, 3x daily at 06:52 / 14:52 / 22:52) runs `~/.local/bin/siem-review.sh`, which pulls the last 9 hours from Loki and Prometheus on `soc` and has Claude review it like a tier-1 analyst. Non-OK verdicts also raise a desktop notification.

This is second-line review — Grafana's provisioned rules (see [[08 Improvements/SIEM-SOC Rollout|SIEM-SOC Rollout]]) remain the real-time alert path. An entry saying "OK" is itself signal: a missing entry means the review pass stopped running.

---

## 2026-07-20 13:23

STATUS: ALERT — Loki unreachable, review pass skipped.

## 2026-07-20 13:24

STATUS: NOTABLE — internal host 192.168.1.6 SSH-scanned websites (07:50) then soc (08:20); identify the source

- **Internal SSH scanning, not internet noise:** 192.168.1.6 (LAN-side, not a Cloudflare/internet source) tripped Suricata on websites ("ET SCAN LibSSH Based Frequent SSH Connections Likely BruteForce", "ET SCAN Potential SSH Scan" → 172.16.25.50:22 at 07:50–07:52) and CrowdSec ssh-bf/ssh-slow-bf on **websites** (07:50–07:52) and then on **soc** (08:20–08:25). Sequential targeting of two hosts — including the SIEM — from an internal address is the unusual pattern worth a look.
- **Likely a scan, not password guessing:** flows are tiny (3–4 packets, ~290 bytes, libssh banner-style connects) and the fleet-wide sshd failure query returned **zero** auth failures, so this looks like connection/banner scanning (nmap/ssh-audit/libssh tool) rather than credential brute force. If 192.168.1.6 is the admin workstation running an authorized scan, downgrade to OK; otherwise investigate that host.
- **Audit CONFIG_CHANGE / sshd-config / modules events are deploy+boot artifacts:** perl activation-script writes with key=sshd-config and auditd rule remove/re-add on nixos (07:29), soc (08:25), plus modprobe storms on nixos (~08:56) and scout (~11:38) match NixOS activations and reboots. Note soc's activation at 08:25 coincides with the CrowdSec hits there — consistent with an admin session doing both.
- **Fleet health clean:** all Prometheus targets up, no failed systemd units, no comin deploy/build/eval failures, no NixOS edge firewall perimeter priority 1–2 IDS alerts.
- **Volumes plausible:** nixos 645k / websites 386k / soc 131k lines; scout only 3.8k, consistent with the laptop being online briefly late in the window (it booted ~11:38). firewall absent from the per-host journal volume vector but its Loki streams exist (suricata query processed its lines) and node exporter is up — likely a label difference, worth confirming the volume query covers firewall.
- One sudo priv-exec on nixos (auid=1000, pts1, 07:28) — single interactive admin escalation, unremarkable.

**Triage (2026-07-20):** resolved — the 192.168.1.6 scan was Thorn (authorized self-scan). Device noted as admin-owned in the review script's prompt so future passes downgrade pure scanning from it.

## 2026-07-20 14:55

STATUS: NOTABLE — admin device (192.168.1.6) SSH sweep tripped crowdsec brute-force scenarios on websites and soc, but no matching sshd auth failures behind them

- **192.168.1.6 SSH activity stayed at scan level, but check the crowdsec side-effects.** Suricata on websites fired "LibSSH Frequent SSH Connections" / "Potential SSH Scan" at 07:50–07:52, and crowdsec logged `ssh-bf`/`ssh-slow-bf` for that IP on websites (07:50–07:52) and again on soc (08:20–08:24). Flow sizes (3–4 packets, ~300 bytes, drop right after banner) and a fleet-wide **empty sshd-failure query** say these were preauth connect/disconnects — banner scanning, not credential attempts — so this fits the confirmed self-testing and stays capped at NOTABLE. Worth confirming crowdsec didn't ban the admin IP, and that the 08:24 pass at the SIEM was part of the same test.
- **Audit "sshd-config"/"identity"/"priv-exec" events on nixos and soc are NixOS activation, not tampering.** The writes come from the perl activation script in /nix/store running as root (rename/symlink of sshd config, /run/wrappers regeneration), immediately followed by auditd rule remove/re-add — the normal signature of a rebuild/deploy. Prometheus shows zero comin deploy/build/eval failures, corroborating clean activations. nixos also rebooted mid-window (udev/modprobe module-load burst with fresh low PIDs).
- **scout logged only 3,780 lines vs 130k–650k for its peers, and isn't in Prometheus at all** — consistent with the roaming laptop being powered on only briefly (its boot-time audit rule load appears late in the window). Expected for that host, but noted since it means scout has near-zero monitoring coverage this window.
- All Prometheus targets up (node, loki, NixOS Edge Firewall, comin ×3), no failed systemd units anywhere, and NixOS edge firewall perimeter Suricata priority 1–2 was completely quiet — no external attack traffic worth mentioning this window.
- Only privileged execs in the audit trail are two `sudo` invocations on nixos by uid 1000 on pts/1 (interactive admin session) — nothing first-seen or unattended.

## 2026-07-20 22:53

STATUS: OK

- All monitored targets up in Prometheus (nixos, soc, websites, NixOS Edge Firewall, Loki, and comin on all three NixOS hosts); zero failed systemd units and zero comin deploy/build/eval failures.
- No Suricata alerts from either sensor (websites EVE and firewall Suricata priority 1–2), no CrowdSec scenario hits, and no sshd auth failures anywhere in the window — quieter than even normal background scanner noise, consistent with websites being reachable only via the Cloudflare tunnel.
- Audit keyed events (identity/privilege/priv-exec/sshd-config/modules/time-change) returned nothing across ~1.34M lines scanned — no first-seen or unusual privilege activity.
- scout is absent from both journal volume and Prometheus targets. That's internally consistent (silent in both systems, not a discrepancy), so it reads as the laptop simply being off or away — but it means the fleet has had no telemetry from it this window; worth confirming next time it should be online.
- Journal volumes look proportionate: nixos ~548k and websites ~531k lines with soc ~100k, in line with soc's lighter role; no host wildly diverging from peers.
- No activity of any kind from 192.168.1.6 in this window — nothing to attribute to admin self-testing.

## 2026-07-21 06:55

STATUS: OK

- All monitored targets are up in Prometheus (nixos, soc, websites, firewall node/comin exporters, Loki), with zero failed systemd units and zero comin deploy/build/eval failures across the window.
- Security signal is quiet across the board: no Suricata EVE alerts on the websites sensor, no priority 1–2 perimeter Suricata hits on NixOS Edge Firewall, no CrowdSec scenario triggers, and zero matches on the audit keys (identity/privilege changes, priv-exec, sshd config, kernel modules, time changes) despite ~1.47M lines scanned.
- Notably, zero sshd failures fleet-wide this window — consistent with websites sitting behind the Cloudflare tunnel rather than exposing SSH, and no internal brute-force noise either.
- scout (roaming laptop) is absent from both Prometheus and Loki, which is internally consistent — it's simply off-network, not a half-dead host. Worth confirming next time it checks in, but expected for a laptop.
- Journal volume distribution (nixos ~688k, websites ~528k, soc ~98k lines over 9h) shows no host wildly out of line with its role; soc being the quietest and the workstation the loudest is the normal shape.
- No activity of any kind observed from 192.168.1.6 in this window — nothing to assess against the authorized-scanning carve-out.

## 2026-07-21 14:55

STATUS: OK

- All monitored targets are up in Prometheus (nixos, soc, websites, firewall node exporters, Loki, and all three comin instances); zero failed systemd units and zero comin deploy/build/eval failures in the window.
- No hits on any detection layer: NixOS edge firewall Suricata priority 1–2 alerts, CrowdSec scenario triggers, and the keyed auditd queries (identity/privilege changes, priv-exec, sshd config, module loads, time changes) all returned empty over ~1.4M lines scanned.
- The only Suricata event on the websites sensor is a single severity-3 informational alert for `update.argotunnel.com` in TLS SNI from 172.16.25.50 — that's the host's own cloudflared client phoning Cloudflare, which is expected infrastructure for a tunnel-fronted VM.
- Journal volumes (nixos ~625k, websites ~533k, soc ~97k lines) look proportionate to each host's role; no host is wildly off from its peers. firewall doesn't appear in the journal-volume vector, but its Suricata stream is clearly ingesting (2.7k lines processed), so log flow from the perimeter is intact.
- scout (roaming laptop) is absent from both Prometheus and Loki — consistent silence across both systems, i.e. simply offline, not a monitoring inconsistency.
- Minor observation, not actionable: the sshd-failure query processed zero lines on a window where scanner background noise is normally expected on websites. Most likely the Cloudflare tunnel is doing its job (no exposed SSH) or the query's stream selector matched nothing; if the next few reviews also show a flat zero, it's worth a one-time check that the query still matches the sshd log labels.

## 2026-07-21 22:56

STATUS: OK

- Single Suricata sev-1 hit on **websites**: a WordPress Gravity SMTP probe (CVE-2026-4020, `/wp-json/gravitysmtp/...`) from 195.178.110.211 via the Cloudflare tunnel at 20:46 CDT. One request, server returned 404, no follow-up traffic — consistent with routine internet-wide CVE scanning, not a targeted or successful exploit.
- **scout** rebooted around 15:41 CDT (audit rules re-added, boot-time modprobe burst) and shows three interactive `sudo` priv-exec events on pts0/pts2 for uid 1000 — matches normal admin use of the laptop, nothing running as an unexpected user or tty.
- NixOS edge firewall perimeter Suricata (prio 1–2), sshd failures, and CrowdSec scenarios were all empty for the window; no brute-force or perimeter IDS activity beyond the one web probe above.
- All Prometheus targets are up, no failed systemd units, no comin deploy/build/eval failures. Note scout has no Prometheus scrape target but is shipping logs to Loki — expected for the roaming laptop, so no up/Loki inconsistency.
- Journal volumes (nixos 600k, websites 538k, soc 100k, scout 70k lines) are in normal proportion for a workstation and a public web VM versus the quieter hosts; nothing an order of magnitude off its peers' pattern.
- No first-seen processes, identity/privilege audit anomalies, sshd-config or time-change events, and no activity at all from 192.168.1.6 this window.

## 2026-07-22 06:56

You've hit your session limit · resets 7:50am (America/Chicago)

## 2026-07-22 14:56

STATUS: OK

- Quiet window overall: no NixOS edge firewall Suricata priority 1–2 alerts, no CrowdSec scenario hits, no sshd auth failures fleet-wide, and zero audit-keyed events (identity/privilege/module/time-change) across all hosts.
- All Prometheus targets are up (node exporters, NixOS Edge Firewall, Loki, comin on all three NixOS hosts), no failed systemd units, and no comin deploy/build/eval failures — the fleet is healthy and deploys are clean.
- The only Suricata activity on the websites sensor is a single long-lived ICMP echo flow from 192.168.1.6 (admin device) to 172.16.25.50, pinging every ~30 seconds since 13:44 local — consistent with an uptime/monitoring ping or authorized self-testing, informational severity only, no auth or payload activity from that source.
- scout logged only ~3.7k journal lines versus 350k–684k on its peers; as a roaming laptop with no Prometheus scrape target this most likely means it was asleep or off-network most of the window, but worth a glance if it was expected to be online today.
- Journal volumes on nixos (684k), websites (556k), and soc (352k) are mutually consistent for a 9-hour window; no host is simultaneously up in Prometheus but silent in Loki (firewall ships Suricata logs and systemd journal, as expected).

## 2026-07-22 22:55

STATUS: OK

- **No threshold-adjacent security events fired.** sshd failures, CrowdSec scenario hits, NixOS edge firewall perimeter Suricata prio 1–2, and audit keyed events (identity/privilege/priv-exec/sshd-config/modules/time-change) all returned zero across the 9h window.
- **All hosts healthy.** Prometheus `up` = 1 for every node/comin/loki target (soc, nixos, websites, firewall); no failed systemd units and no comin deploy/build/eval failures.
- **Only Suricata activity is admin-box ICMP.** Every alert on the websites sensor is "GPL ICMP PING *NIX" (informational, sev 3) from 192.168.1.6 → 172.16.25.50 — the admin's own device doing echo probes to the web VM's internal IP. Pure scanning from that host, well within the confirmed self-testing baseline; no auth attempts or payloads accompany it, so it does not escalate.
- **Journal volumes track host roles.** nixos 782k (workstation) > websites 542k (public web VM) > soc 381k (SIEM) > scout 59k (roaming laptop, expected low). No host is silent-while-up or wildly off its peers.
- **Minor note, not a gap:** the firewall is absent from the per-host journald volume vector but is `up` in Prometheus and does ship logs (its Suricata query scanned 2337 lines) — consistent with FreeBSD not using journald, not a Loki/Prometheus inconsistency.

## 2026-07-23 06:56

STATUS: NOTABLE — nixos audit cluster rewrote /etc/shadow, sshd config, and removed sudo/su audit rules (activation-style, confirm it was an intended rebuild)

- **nixos privileged audit burst (~01:11 window):** an unset-auid (auid=4294967295) nix-store `perl` running as root fired `identity` (rename/chown on passwd/shadow-class files), `sshd-config`, `privilege`, and `modules` keys, plus `CONFIG_CHANGE op=remove_rule` deleting the `priv-exec` audit rules on `/run/wrappers/bin/sudo` and `/su`. Signature is a textbook NixOS activation/rebuild footprint (system context, nix-store perl, clustered timestamps) — almost certainly a legit deploy, but it's exactly the "privileged config tampering" shape, so confirm a rebuild ran on nixos. Only `remove_rule` events are visible here; a human should verify the rules were re-added.
- **Interactive sudo on nixos looks normal:** two `priv-exec` events with auid=1000/uid=1000, tty=pts4, ses=4 — the admin using sudo directly. Consistent with a hands-on session (matching the rebuild above).
- **Perimeter/edge clean:** NixOS edge firewall Suricata prio 1–2 empty, sshd failures empty, CrowdSec scenario hits empty, no failed systemd units, no comin deploy/build/eval failures. No threshold-rule territory triggered.
- **Admin box (192.168.1.6) only pinging:** all websites-sensor Suricata alerts are informational `GPL ICMP PING *NIX` from 192.168.1.6 → 172.16.25.50, a single long-lived flow. ICMP only, no scan/auth/payload — below the NOTABLE cap for authorized self-testing; noted for completeness.
- **Log volume sane vs peers:** nixos 1.21M (workstation, expected high), websites 527k, soc 487k. scout at 940 lines is low but it's the roaming laptop and has no Prometheus node target, so it's away/mostly-off — not an up-but-silent inconsistency.
- **No Prometheus/Loki inconsistencies:** every host reporting `up=1` (nixos, soc, websites, NixOS Edge Firewall, loki, comin×3) is also producing logs; nothing up-in-Prometheus-but-dark-in-Loki.

## 2026-07-23 14:53

STATUS: NOTABLE — nixos journal volume ~20–28× below the two servers; sustained admin ICMP to websites

- **nixos log volume far below peers**: nixos 23,244 vs soc 644,069 and websites 530,463 lines this window. Likely just workstation-vs-server role difference and nixos shows `up=1`, but a 20–28× gap is worth a glance to confirm journald/promtail isn't silently dropping on the workstation.
- **Admin box (192.168.1.6) sustained ICMP ping to websites** (172.16.25.50): a single flow started 01:58 and kept re-firing GPL ICMP PING *NIX every ~30s for 1,400+ packets across the window. Informational sev-3, pure ping from the admin device → consistent with authorized self-testing; capped at NOTABLE. No auth attempts, payloads, or lateral movement from that IP.
- **scout (roaming laptop) is dark**: absent from both Loki journal volume and Prometheus `up`. Expected for an off-network roaming host, but confirm it's intentionally offline and not a dropped agent.
- **Perimeter and threshold surfaces are clean**: NixOS edge firewall Suricata prio 1–2 empty, sshd failures none, CrowdSec scenario hits none, no audit identity/privilege/module/time-change events.
- **Fleet health green**: all node/comin/loki/firewall targets `up=1`, zero failed systemd units, zero comin deploy/build/eval failures. firewall up in Prometheus with no journald stream is expected (ships suricata only, which was empty).
- **Internal consistency holds**: every Prometheus-up host that should ship to Loki did (nixos/soc/websites present); no "up but silent" mismatches beyond the expected firewall/scout cases.

## 2026-07-23 18:25

STATUS: NOTABLE — authorized RED-team exercise (out-of-band, not a scheduled pass): full unauth→admin chain proven against OWASP Juice Shop v20.1.1 on localhost:3000

- **This is an operator-run exercise, not the timer pass.** Target is a deliberately-vulnerable lab app (`localhost:3000`), so the findings are expected — logged here so the chain and its IOCs are on record and don't read as an unexplained intrusion if they surface in fleet telemetry. Full write-up: [[Juice Shop Assessment 2026-07-23]].
- **Chain proven end-to-end, non-persistent (no writes, no data mutation):** `/ftp` directory-listing → Poison-Null-Byte (`%2500.md`) bypass of the `.bak` extension filter (403→200) exfiltrated a 750 KB lockfile → SQLi login `' OR 1=1--` returned an RS256 admin JWT (id=1, `admin@juice-sh.op`, role=admin) with no password → stolen token dumped all 22 users via `/api/Users` (200). Password field is stripped in v20; emails/roles/lastLoginIp/deluxeToken are not.
- **SCA (Crossview + osv-scanner) on the leaked lockfile:** 144 vulnerable packages, 324 advisories, **184 unique CVEs** — heaviest in tar/handlebars/lodash/jsonwebtoken/js-yaml (proto-pollution, template-RCE, JWT-verification gadgets).
- **Detection notes for the real SOC (what to alert on if this pattern ever hits production assets):** `%2500` / null-byte in request URIs, especially a 403→200 flip on the same path; `' OR 1=1--` (and SQL metacharacters) in login request bodies; a single freshly-issued token immediately performing a full-table `/api/Users` read. None of these are Juice-Shop-specific.
- **No impact to the monitored fleet.** This exercise ran against the isolated lab target only; nixos/soc/websites/firewall unaffected. Cross-refs: [[SOC Live Status]], [[Security Map]].

## 2026-07-23 22:52

STATUS: OK

- **Clean window across all threshold-adjacent channels:** zero sshd auth failures, zero CrowdSec scenario hits, zero NixOS edge firewall perimeter Suricata prio 1-2 events, zero audit keyed events (identity/privilege/priv-exec/sshd-config/modules/time-change), no failed systemd units, and no comin deploy/build/eval failures on any host.
- **Only IDS activity is benign admin self-test:** every websites-sensor Suricata alert is `GPL ICMP PING *NIX` (sev-3 informational) from 192.168.1.6 → 172.16.25.50, a single sustained flow (~113 pings, one every ~30s, 21:54→22:51). This is the admin box doing pure ICMP against the web VM's internal IP — no scanning-beyond, no auth, no payloads — so it stays within the authorized-self-test exemption; likely a connectivity/uptime probe.
- **All monitored hosts up:** Prometheus `up=1` for every node/comin/loki/firewall target; firewall reporting via its exporter as expected (its absence from journal volume is normal — NixOS host with systemd journal).
- **scout inconsistency (minor, expected for a roaming laptop):** shipping Loki journal (988 lines) but has no Prometheus node/comin scrape target — logging alive, just unmonitored. No action, noting for baseline.
- **Journal volumes consistent with roles:** websites highest (531k) as the public web VM, soc 147k (SIEM), nixos 24k, scout 988 (mostly offline laptop) — no host far off its expected profile; nothing resembling a log-flood or a silent-but-up host.
- **No first-seen process/auth/audit anomalies surfaced** in the 9h window; nothing warranting escalation beyond what threshold rules already cover.

## 2026-07-24 06:56

STATUS: NOTABLE — nixos reboot/auditd re-init mid-window + scout near-silent; admin-box ICMP only

- **nixos rebooted ~6.6h into the window**: audit shows two full `CONFIG_CHANGE op=add_rule` cycles (identity/privilege/sshd-config/modules/time-change/priv-exec) ~38s apart at ~06:39-ago, plus a burst of boot-time `modprobe`/udev module loads — all `auid=4294967295 uid=0` (system context, no interactive user). Consistent with a deploy/reboot, not tampering, but no comin failure or failed unit was logged to explain it — worth a glance.
- **scout is near-silent in Loki (97 lines vs nixos 377k / soc 87k / websites 530k)** and absent from Prometheus `up` entirely — consistent with the roaming laptop being off/asleep, no Prometheus-up-but-Loki-silent inconsistency. Flagging only so a genuine agent outage isn't mistaken for normal roaming.
- **All Suricata alerts on websites are from admin box 192.168.1.6 → 172.16.25.50, and are purely `GPL ICMP PING *NIX` (sev 3, informational)** — a single long-lived echo flow (started 04:48, alerting past 06:08). Pure ICMP/scanning from the admin device = authorized self-testing; capped at NOTABLE, no auth/exploit/lateral component seen.
- **Clean across threshold-adjacent sources**: NixOS edge firewall perimeter Suricata prio 1-2 empty, sshd failures empty, CrowdSec scenario hits empty — no brute-force or IDS activity under the radar.
- **Fleet health green**: all monitored hosts `up=1` (nixos/soc/websites node+comin, NixOS Edge Firewall, loki), zero failed systemd units, zero comin deploy/build/eval failures.
- websites log volume (530k) leads the fleet but is expected for the public web VM and shows no anomalous signature beyond the admin ping noise above.

## 2026-07-24 14:55

STATUS: NOTABLE — sustained 9h ICMP flow from admin box 192.168.1.6 → websites; otherwise clean

- **Only real signal:** a single long-lived flow (flow_id 314754961763884) from admin device **192.168.1.6 → websites 172.16.25.50**, started 04:48 and still running at 14:11 (~9.4h), firing "GPL ICMP PING *NIX" (sev 3 / informational) every ~30s. Low-rate ICMP keepalive pattern, not a flood — consistent with authorized self-test/monitoring from the admin box, capped at NOTABLE. No accompanying auth/exploit/lateral traffic from that host, so no escalation warranted, but worth a human eyeball since it's a persistent single flow the threshold rules won't page on.
- **All threshold-clean:** sshd failures, CrowdSec scenario hits, and NixOS edge firewall perimeter Suricata prio 1-2 all returned **zero** for the window — no brute force, no perimeter IDS hits.
- **Audit keyed events empty:** no identity, privilege, priv-exec, sshd-config, kernel-module, or time-change events across the fleet (887k lines scanned, 0 matches) — no under-threshold auth/privilege anomalies.
- **Infra healthy:** all `up` targets =1 (node exporters on nixos/soc/websites/NixOS Edge Firewall, Loki, comin on nixos/soc/websites); **zero failed systemd units** and **zero comin deploy/build/eval failures** — no silent deploy breakage.
- **Log volume:** websites 529k » nixos 118k » soc 81k. websites leading is expected for the public web VM (Suricata + web logs); nothing indicates a host far off its own baseline, though no per-host historical baseline is in this window to confirm.
- **Expected absences:** scout (roaming laptop) absent from both Loki and Prometheus — normal off-network; firewall absent from journal-volume is expected (BSD, no journald) and it is confirmed shipping to Loki (2,129 lines processed). No up-in-Prometheus/silent-in-Loki inconsistencies.

## 2026-07-24 22:56

You've hit your weekly limit · resets Jul 26, 10am (America/Chicago)

## 2026-07-25 06:56

You've hit your weekly limit · resets Jul 26, 10am (America/Chicago)

## 2026-07-25 14:56

You've hit your weekly limit · resets 10am (America/Chicago)

## 2026-07-25 22:53

You've hit your weekly limit · resets 10am (America/Chicago)

## 2026-07-26 06:52

You've hit your weekly limit · resets 10am (America/Chicago)

## 2026-07-26 14:56

STATUS: OK

- **All threshold surfaces clean:** every host `up=1` in Prometheus (nixos, soc, websites node exporters; firewall; comin on nixos/soc/websites), zero failed systemd units, zero comin deploy/build/eval failures, no sshd auth failures, no CrowdSec scenario hits, and NixOS edge firewall perimeter Suricata returned no prio 1–2 events.
- **nixos rebooted mid-window (~3.3h ago), benign:** the audit stream is entirely boot-time ruleset reload (`CONFIG_CHANGE op=add_rule` for identity/privilege/priv-exec/sshd-config/modules/time-change) plus `modprobe`/udev module loads, all `auid=4294967295`, `uid=0`, low ppid — normal startup, not runtime tampering. One later runtime `modprobe` (pid 2890919) also unremarkable. No failed units or comin errors accompanied it, so it reconciles as a clean rebuild/reboot.
- **nixos journal volume elevated but explainable:** 1.94M lines vs websites 539k / soc 94k — consistent with its workstation role plus the reboot's audit `modules` spam; not anomalous against peers given the role difference. No baseline flag.
- **websites `.env` scanning is expected internet noise:** sequential GETs for `/.env`, `/app/.env`, `/admin/.env`, `/member/.env`, `/new/.env`, `/core/.env` from external XFF `103.221.220.62` via the Cloudflare tunnel (127.0.0.1:8080), all HTTP 404, low-confidence INFO sigs — commodity scanner, no hits. The `update.argotunnel.com` SNI alert is the tunnel itself.
- **No activity from admin box 192.168.1.6** and nothing beyond scanning anywhere; no lateral movement, exploit payloads, or auth attempts observed on internal segments.
- **scout silent in both Loki and Prometheus** — consistent (not an up-in-Prometheus/silent-in-Loki inconsistency); expected for a roaming laptop that's off/away.

## 2026-07-26 22:56

STATUS: OK

- All five detection feeds empty for the window: Suricata (websites sensor), NixOS edge firewall perimeter Suricata prio 1–2 (2,739 lines scanned, 0 matches), sshd failures, CrowdSec scenarios, and audit keyed events (1.14M lines scanned, 0 identity/privilege/module/time-change hits) — no first-seen auth, exec, or privilege activity.
- Prometheus healthy across the board: all node exporters (nixos, soc, websites, firewall) + Loki up=1, and comin up=1 on nixos/soc/websites. Zero failed systemd units and zero comin deploy/build/eval failures.
- Journal volume ordering is as expected — websites 529k (public VM, internet-facing noise) > nixos 362k (workstation w/ full audit logging) > soc 85k (SIEM VM); no host wildly off its role, though there's no stored baseline to compare against trend.
- No Loki-vs-Prometheus inconsistency: the firewall is up in Prometheus and shipping (its logs land in the perimeter Suricata stream, not the journald volume query), so its absence from journal-volume is by design, not a silent host.
- scout (roaming laptop) is absent from both Prometheus `up` and Loki — consistent offline state, expected for a roaming device, not a monitoring gap.
- No activity from admin box 192.168.1.6 in any feed this window; nothing to cap or escalate.

## 2026-07-27 06:53

STATUS: OK

- **All health checks clean:** every host (nixos, soc, websites, firewall node exporters + loki + comin) reports `up=1`; zero failed systemd units, zero comin deploy/build/eval failures, zero sshd failures, zero CrowdSec scenario hits, and zero NixOS edge firewall perimeter prio-1/2 alerts across the 9h window.
- **nixos journal volume runs high vs. peers** (~1.09M lines vs. websites 527k, soc 86k). Consistent with an interactively-used workstation (see sudo below) and no failed/looping units to explain a spam source, so likely benign — but worth a baseline check since no clear driver is visible in this window.
- **Audit events are normal and confined to nixos:** one `priv-exec` sudo (auid=1000→euid=0, tty=pts3 — legitimate admin), and one `modules` modprobe via kmod with auid unset (system-initiated module load, not user-driven). No identity/privilege/sshd-config/time-change events anywhere; soc and websites produced no keyed audit activity (expected for quiet headless VMs).
- **Only Suricata hit on websites is expected internet background:** a single GET `/.env` probe (ET INFO Hidden Environment File, sev 3, HTTP 404) from XFF 45.61.148.157 — one-shot scanner noise, no follow-on, correctly served 404. Not unusual.
- **No activity from 192.168.1.6 (admin device) this window** — nothing to adjudicate.
- **scout (roaming laptop) is absent from both Prometheus `up` and Loki journal volume** — consistent with the device being off/away rather than an outage, but flagging so its silence isn't mistaken for coverage.

## 2026-07-27 14:53

STATUS: NOTABLE — Suricata firing repeatedly on internal Alloy→Loki traffic (benign but noisy); fleet-wide auditd rule reloads consistent with a rolling deploy/reboot

- **Suricata "HTTP Request abnormal Content-Encoding header" (sid 2221033) firing continuously** on websites sensor for the single flow `172.16.25.50:32986 → 172.16.25.51:3100` — this is websites' own Alloy agent (`Alloy/v1.17.1`) pushing to soc's Loki (`/loki/api/v1/push`, HTTP 204 OK), with `http.anomaly.count` climbing past 421 on one long-lived flow. Internal monitoring pipeline, all responses successful → **benign false positive**, but worth a suppression/tuning rule so it stops flooding the sensor.
- **All three hosts reloaded auditd rules within the window** (nixos ~1.8h ago, websites ~1h, soc ~1h — `CONFIG_CHANGE op=add_rule` for identity/privilege/priv-exec/sshd-config/modules/time-change, all `auid=unset` = system context). Staggered timing + comin all `up` with zero deploy/build/eval failures ⇒ consistent with a successful **rolling config deploy**, not tampering. No rule *deletions* seen.
- **nixos shows a full boot signature** (modprobe/udev-worker module loads at low PIDs, uid=0, auid=unset) → nixos rebooted this window, which explains its elevated journal volume (768k lines vs websites 408k, soc 143k). Volume skew is expected, not anomalous.
- **Clean on the threshold surfaces:** zero sshd auth failures, zero CrowdSec scenario hits, zero NixOS edge firewall perimeter prio-1/2 alerts, zero failed systemd units. No internet-facing scanner noise of note.
- **No activity from admin box 192.168.1.6** this window (no scans, no auth, no payloads) — nothing to escalate there.
- **scout (roaming laptop) absent from both Loki and Prometheus** — but it's also not `up` in Prometheus, so this is consistent offline/roaming state, not a Prometheus-up-but-Loki-silent inconsistency. No action.

## 2026-07-27 22:54

STATUS: OK

- All monitored targets are up in Prometheus (node, loki, comin on nixos/soc/websites, firewall), with zero failed systemd units and zero comin deploy/build/eval failures in the window.
- The only Suricata activity on the websites sensor is repeated severity-3 "abnormal Content-Encoding header" hits on the host's own Alloy agent pushing to Loki on soc (172.16.25.50 → 172.16.25.51:3100, `/loki/api/v1/push`, all HTTP 204). That's the snappy-compressed telemetry pipeline tripping a protocol-decode rule — benign self-noise, but a good candidate for a suppress rule since it's generated 430+ anomaly counts on one flow.
- Audit keyed events on nixos are routine: three successful interactive `sudo` executions by uid 1000 on pts10/pts12 (admin's own session), plus one kernel module load via `modprobe` spawned by PID 1 (system-initiated, no login session) — consistent with normal driver/module autoload rather than manual insertion.
- No sshd authentication failures, no crowdsec scenario hits, and no priority 1–2 perimeter IDS alerts anywhere in the 9h window — quieter than typical for the internet-facing side, but nothing inconsistent given websites sits behind the Cloudflare tunnel.
- Log volume split (nixos 1.86M lines, soc 649k, websites 32.5k) is skewed toward the workstation, which is expected given its auditd ruleset; nothing suggests log flooding or a silenced host.
- scout is absent from both Prometheus and Loki — consistent with the roaming laptop being offline rather than a collection gap (no up-but-silent contradiction). firewall reports metrics and its Suricata logs are present in Loki, so its pipelines agree too.

## 2026-07-28 06:54

STATUS: OK

- All monitored targets are up in Prometheus (node, NixOS Edge Firewall, loki, comin), with zero failed systemd units and zero comin deploy/build/eval failures across the fleet.
- Auth and audit surfaces are quiet: no sshd failures, no CrowdSec scenario hits, and no audit-keyed events (identity/privilege changes, priv-exec, sshd config, kernel modules, time changes) anywhere in the 9h window.
- scout is absent from both Prometheus and Loki — consistent silence, so this reads as the laptop simply being off/roaming rather than a telemetry gap or the up-but-silent inconsistency pattern. No action needed unless it stays dark unusually long.
- Only IDS activity on websites was two informational Suricata hits for `/.env` probes (XFF 94.154.43.179 and 91.92.47.153, ~3h apart, both 404). Routine internet scanner background; NixOS edge firewall perimeter logged no priority 1–2 alerts.
- Journal volume: nixos 937k lines vs soc 162k and websites 31k. The workstation being the loudest host is plausible given desktop + auditd churn, but at ~6× its nearest peer it's worth a glance at top talkers next window if it persists; nothing in the alert/audit queries suggests it's security-relevant.
- No activity from 192.168.1.6 appeared in any queried stream this window — nothing to assess against the authorized-scanning carve-out.

## 2026-07-28 14:52

STATUS: OK

- All monitored targets are up in Prometheus (node, loki, comin, firewall), with zero failed systemd units and zero comin deploy/build/eval failures across the fleet.
- Auth surface is quiet: no sshd failures, no CrowdSec scenario hits, and no priority 1–2 perimeter IDS alerts in the window — quieter than typical internet background, but nothing contradicts it (websites' SSH sits behind the Cloudflare tunnel).
- Audit CONFIG_CHANGE bursts on soc and websites (~09:25, three seconds apart) are auditd rule loads (op=add_rule, res=1, auid unset — i.e., the auditd service itself), with the standard key set (identity/privilege/priv-exec/sshd-config/modules/time-change). The near-simultaneous timing across two hosts looks like a coordinated deploy or service restart, consistent with comin showing no failures. nixos shows no matching reload, which is worth a glance next window but not alarming.
- The Suricata alerts on the websites sensor are self-inflicted: Alloy on websites (172.16.25.50) POSTing to Loki on soc (172.16.25.51:3100) trips "abnormal Content-Encoding header" (snappy-compressed push payloads, HTTP 204 responses). Benign telemetry noise — a suppress rule for sig 2221033 on that flow would clean up the sensor.
- Log volume split (nixos 617k / soc 96k / websites 37k) has the workstation ~6× its nearest peer; plausible for an interactive desktop but no baseline in this window to compare against. No host is silent in Loki while up in Prometheus.
- scout is absent from both Prometheus and Loki — consistent absence (laptop off or off-network), not a telemetry inconsistency.

## 2026-07-28 22:55

STATUS: ALERT — unrecognized internal host 172.16.25.50 probing 172.16.25.4:27017 (MongoDB) with an ATTACK_RESPONSE signature match

- **Internal DB probing on websites' eth0 (15:31–15:32 CDT):** 172.16.25.50 pushed ~1.8 MB / 1,382 packets to 172.16.25.4 on port 27017 in one ~22s flow, firing both "ET HUNTING SQL Database Version Discovery" (high confidence) and "GPL ATTACK_RESPONSE id check returned root" (a `uid=0(root)` string on the wire). Suricata couldn't parse the app protocol ("failed"), so this is not normal MongoDB client traffic — it looks like an aggressive version/vuln scan or exploit attempt. Neither IP is the sanctioned admin device (192.168.1.6), and both severities sit below the paging threshold, so this would not have been caught by existing rules. Recommend identifying what 172.16.25.50 and .4 are (container/VM subnet on websites?) and whether anything is actually listening on 27017.
- **nixos journal volume is a strong outlier:** 917k lines in 9h versus 96k (soc) and 27k (websites) — roughly 10–34× its peers and ~83% of all fleet log lines. No matching audit-key, failed-unit, or auth signal accompanies it, so it's most likely a chatty/looping service rather than an attack, but worth a look at what's flooding the journal.
- **scout is completely absent** from both Loki volume and Prometheus `up` — consistent silence across both systems (no up-but-silent inconsistency), so most plausibly the laptop is just off/roaming. Flagging since a host contributing zero telemetry is also what a dead log agent looks like.
- All other checks clean: every scraped target up, zero failed systemd units, zero comin deploy/build/eval failures, zero sshd failures fleet-wide, zero crowdsec scenario hits, zero firewall Suricata priority 1–2 IDS events, and zero identity/privilege/module/time-change audit events.
- Two WordPress `wlwmanifest.xml` scanner probes hit guildedthorn.com via the Cloudflare tunnel (XFF 82.102.18.124, 143.244.57.121), both 404 — routine internet background noise, nothing further.

## 2026-07-29 06:55

STATUS: OK

- All monitored hosts (nixos, soc, websites, firewall) are up in Prometheus, with zero failed systemd units and zero comin deploy/build/eval failures across the fleet.
- No Suricata alerts on the websites sensor, no priority 1–2 hits at the NixOS edge firewall perimeter (2,114 perimeter lines scanned, all below threshold), no sshd failures, and no CrowdSec scenario hits in the window — even the expected internet-scanner background is absent, which is quiet but not alarming for a Cloudflare-tunneled web host.
- The audit keyed-event query (identity/privilege/priv-exec/sshd-config/modules/time-change) processed ~980k lines and returned zero matches — no first-seen privilege or identity activity anywhere.
- scout (roaming laptop) is absent from both Loki journal volume and Prometheus targets — consistently offline rather than half-silent, which fits a laptop that's simply not on the network; no inconsistency to chase.
- firewall shows no journal volume, but that's expected (NixOS with systemd journal) and its Suricata stream is actively shipping, so log flow from the perimeter is confirmed healthy.
- Journal volumes: nixos 744k lines vs soc 93k and websites 27k. The workstation being ~8x its peers is plausible for its role, but worth a glance at top units on nixos next window if it stays this loud — no error/audit signal accompanies it.

## 2026-07-29 14:56

STATUS: ALERT — websites VM probed internal MongoDB (172.16.25.4:27017) with "id check returned root" attack-response hits

- **Priority finding:** At 12:02:50, a single TCP flow from 172.16.25.50 (the websites VM's own address — same source as its cloudflared traffic) to 172.16.25.4:27017 fired "ET HUNTING SQL Database Version Discovery" plus two "GPL ATTACK_RESPONSE id check returned root" alerts, with ~1.9 MB sent to the server across ~1,400 packets. A `uid=0(root)` string plus DB version discovery on an internal flow originating from the internet-exposed web VM is the classic post-compromise lateral-movement shape. This is not the admin box (192.168.1.6), so the authorized-scanning carve-out does not apply. Recommend immediately identifying the process on websites that owned port 45284, confirming whether 172.16.25.4 legitimately runs MongoDB, and checking whether this flow matches any known backup/sync job (which could make it a content false positive — e.g. shell output stored in the DB).
- No threshold rule would have paged on this: the signatures are severity 2–3 / informational, there were zero crowdsec scenario hits, zero sshd failures, and zero firewall Suricata priority 1–2 IDS events in the window — so the flow above is the only corroboration path.
- The other websites sensor alert (TLS SNI `update.argotunnel.com` to Cloudflare) is the expected cloudflared update check for a tunnel-fronted host — benign.
- **Secondary:** nixos emitted ~825k journal lines in 9h versus ~93k (soc) and ~30k (websites) — roughly 9–28× its peers. Nothing keyed in the audit queries matched, so it isn't identity/privilege audit noise per se, but worth identifying which unit is flooding the journal.
- Fleet health is otherwise clean: all node, loki, NixOS Edge Firewall, and comin exporters up; no failed systemd units; no comin deploy/build/eval failures.
- scout is absent from both Prometheus and Loki — consistent with the laptop simply being offline, not a collection inconsistency.

## 2026-07-29 22:52

STATUS: OK

- All monitored hosts (nixos, soc, websites, firewall) report up in Prometheus, with no failed systemd units and no comin deploy/build/eval failures. Node and comin exporters healthy across the fleet.
- **scout is absent from both Loki and Prometheus** — consistent across both systems, so this reads as the roaming laptop simply being offline, not a telemetry gap. No action needed unless it stays dark unusually long.
- The only IDS activity is a routine `.env`-hunting sweep against websites (guildedthorn.com) from 185.177.72.5 via the Cloudflare tunnel: a couple hundred GETs for `/laravel/.env`, `/symfony/.env`, `/payment-service/.env`, etc. (curl user-agent), all returning 404 in a ~30-second burst around 22:52. Standard internet scanner background; nothing was served.
- Zero sshd auth failures, zero CrowdSec scenario hits, zero firewall Suricata priority 1–2 IDS alerts, and zero keyed audit events (identity/privilege/module/time changes) across ~800k audited lines in the window.
- Journal volumes look proportionate for their roles: nixos (workstation) 569k lines, soc 95k, websites 35k — no host wildly off from its expected chattiness, and no host silent in Loki while up in Prometheus.
- Nothing from 192.168.1.6 in the window — no authorized scan traffic and, more importantly, nothing beyond scanning either.

## 2026-07-30 06:54

STATUS: NOTABLE — nixos journal volume ~8–16x its peers with no corroborating security signal; verify against baseline

- **nixos logged 833,057 journal lines in 9h vs soc 102,901 and websites 51,502.** Nothing malicious corroborates it (no auth failures, no unusual audit events, no IDS hits from that host), so this is most likely a chatty service or verbose audit ruleset rather than compromise — but it's exactly the kind of volume skew threshold rules miss, so worth a quick baseline comparison and a `journalctl` top-offenders check on nixos.
- **websites saw a routine `.env` discovery sweep** (dozens of `GET .../%2eenv` paths, `curl/8.7.1`, XFF 185.177.72.5, all 404, hitting the loopback sensor behind the Cloudflare tunnel). Standard internet scanner background; nothing was served.
- **Audit keyed events fleet-wide were just two root `modprobe` module loads on nixos** via the Nix-store kmod binary — normal kernel module autoloading, not manual or suspicious module insertion.
- **Fleet health is clean:** all Prometheus targets up (node, loki, NixOS Edge Firewall, comin), zero failed systemd units, zero comin deploy/build/eval failures, firewall Suricata priority 1–2 IDS empty, no CrowdSec scenario hits.
- **Zero sshd failures across the fleet** — consistent with SSH not being internet-exposed; even the usual scanner brute-force background is absent this window.
- **scout is absent from both Prometheus and Loki**, which is internally consistent (roaming laptop offline), not a monitoring gap; no activity from the admin device 192.168.1.6 this window.

## 2026-07-30 14:53

STATUS: OK

- Highest-severity item: one Suricata sev-1 hit on websites for a brand-new vBulletin RCE attempt (CVE-2026-61511, rule published 2026-07-27) — a POST to guildedthorn.com via the tunnel (XFF 182.253.228.230) at 14:44. Server returned 404, the stack doesn't run vBulletin, and there was no follow-up traffic from that source, so this reads as spray-and-pray exploitation; IDS-hit alerting already covers paging on it.
- Remaining web-facing activity is routine scanner noise: `/.env` and `/backup/.env` probes (XFF 144.172.91.236, ~08:47), all 404. The argotunnel.com TLS alert is cloudflared's own update check — benign.
- Fleet health is clean: all Prometheus targets up, zero failed systemd units, zero comin deploy/build/eval failures, zero sshd failures, no CrowdSec scenario hits, and no priority-1/2 events from the NixOS edge firewall perimeter sensor.
- Audit keyed events show only a single sudo priv-exec on nixos (uid 1000, interactive pts0 session) — normal admin use, nothing first-seen or unusual.
- scout is absent from both Loki and Prometheus, which is internally consistent (laptop simply offline) rather than a monitoring gap; the firewall is up in Prometheus and its suricata stream is flowing to Loki, so no up-but-silent mismatch anywhere.
- nixos journal volume (584k lines) is ~6x soc and ~22x websites this window. Plausible for an auditd-instrumented workstation in active use, but there's no baseline in this data — worth a glance at next review to confirm it's typical rather than a runaway logger.

## 2026-07-30 22:53

STATUS: NOTABLE — single failed vBulletin RCE attempt (CVE-2026-61511) against guildedthorn.com; no follow-on activity

- **Failed exploit attempt on websites**: two Suricata sev-1 alerts (one flow) for "vBulletin Unauthenticated RCE (CVE-2026-61511)" — a POST to `/` on guildedthorn.com via the Cloudflare tunnel, real client `182.253.228.230` (XFF). The server returned **404** (no vBulletin runs there), the signature is 3 days old (2026-07-27), and there is exactly one flow with no follow-on requests, no crowdsec hits, and no other alerts from that IP. Reads as opportunistic CVE spray that missed; no compromise indicators. Worth a glance since it's a fresh sev-1 exploit sig rather than routine SSH scanning, but no action needed.
- **Perimeter and auth clean**: NixOS edge firewall Suricata priority 1–2 empty, crowdsec scenario hits zero, and sshd failures zero across all hosts for the whole 9h window.
- **Audit trail quiet**: the only keyed audit event fleet-wide is one interactive `sudo` on nixos (auid/uid 1000, pts0) — normal admin use. No identity, module-load, time-change, or sshd-config events.
- **Fleet health nominal**: all Prometheus targets up (node, loki, NixOS Edge Firewall, comin on all three NixOS hosts), zero failed systemd units, zero comin deploy/build/eval failures.
- **scout absent from both Loki and Prometheus** — consistently absent, not a Loki/Prometheus mismatch, so this is the roaming laptop being off/away rather than a telemetry gap.
- Journal volume split (nixos 570k / soc 97k / websites 42k) is workstation-heavy but internally consistent with nixos carrying the auditd load; nothing wildly off among reporting peers.

## 2026-07-31 06:56

STATUS: OK

- All monitored targets are up (node, loki, comin, firewall exporters), no failed systemd units, and no comin deploy/build/eval failures — fleet health is clean.
- Zero sshd failures, zero crowdsec scenario hits, and zero audit-keyed events (identity/privilege/priv-exec/sshd-config/modules/time-change) across the window — no first-seen or unusual auth/audit activity to chase.
- NixOS edge firewall perimeter Suricata shows no priority 1–2 alerts; websites sensor logged a single low-severity WordPress scanner probe (`wlwmanifest.xml`, XFF 47.129.185.138 via the Cloudflare tunnel, 404) — routine internet background, nothing beyond typical.
- Journal volume split: nixos 552k, soc 97k, websites 27k lines. nixos dominating is expected for the workstation (desktop session + auditd chatter), and the audit sweep over those lines matched nothing, so no volume-driven concern this window.
- scout is absent from both Prometheus targets and Loki — consistent absence (not a metrics/logs mismatch), so most likely the laptop is simply off/roaming; worth a glance next window if it stays dark while expected in use.
- No activity of any kind observed from 192.168.1.6 this window.

## 2026-07-31 14:54

STATUS: OK

- All monitored targets are up in Prometheus (nixos, soc, websites, NixOS Edge Firewall, Loki, and all three comin exporters), with zero failed systemd units and zero comin eval/build/deploy failures in the window.
- Auth and detection layers are quiet: no sshd failures, no CrowdSec scenario hits, no priority 1-2 Suricata alerts at the perimeter, and no audit-keyed identity/privilege/module/time-change events across ~860k audit lines scanned.
- The websites sensor logged a `.env` enumeration sweep against guildedthorn.com (`/twilio/*/​.env` paths, curl/8.7.1, XFF 185.177.72.100 via the Cloudflare tunnel, starting ~14:28 CDT). Every request returned 404 and no exploit payloads followed — typical internet scanner background, no action needed unless the source escalates.
- scout (roaming laptop) is absent from both Loki and the Prometheus `up` set — consistent with the machine simply being off, and not the up-in-Prometheus/silent-in-Loki inconsistency pattern. Worth a glance if it was expected to be online this window.
- Journal volume: nixos ~601k lines vs soc ~97k and websites ~52k. That's 6–12× its peers, but expected for an interactive workstation versus headless VMs; no accompanying anomaly (no audit events, no failures) that would suggest log flooding.
- No activity at all from 192.168.1.6 in this window's alert data — nothing to assess against the authorized self-scanning baseline.

## 2026-07-31 22:52

STATUS: OK

- All monitored hosts are healthy: every Prometheus target (node, loki, NixOS Edge Firewall, comin) reports up, no failed systemd units, and no comin deploy/build/eval failures in the window.
- Auth and audit surfaces are clean: zero sshd failures fleet-wide, zero crowdsec scenario hits, and zero keyed audit events (identity/privilege/priv-exec/sshd-config/modules/time-change) across ~834k audit lines scanned.
- Suricata on websites shows only routine internet background: WordPress wlwmanifest probes (XFF 85.204.70.114, 146.70.194.222) and a longer `.env`-path enumeration session ~14:28–14:30 from 185.177.72.100 (curl/8.7.1, ~1,250 requests on one Cloudflare-tunnel flow) — all returned 404, no follow-on auth or exploit activity, and no crowdsec trigger. Pattern matches typical mass scanning.
- NixOS edge firewall perimeter Suricata had zero priority 1–2 alerts in the window.
- scout (roaming laptop) is absent from both Prometheus targets and Loki — consistent with being powered off rather than a telemetry inconsistency; no host is up in metrics while silent in logs.
- Journal volume skew: nixos logged 576k lines vs 99k (soc) and 54k (websites). Plausible for a desktop workstation and uncorroborated by any audit/unit/auth anomaly, but worth a glance at top nixos units if it persists next window.

## 2026-08-01 06:56

Your organization has disabled Claude subscription access for Claude Code · Use an Anthropic API key instead, or ask your admin to enable access

## 2026-08-01 14:55

Your organization has disabled Claude subscription access for Claude Code · Use an Anthropic API key instead, or ask your admin to enable access

## 2026-08-01 22:56

Your organization has disabled Claude subscription access for Claude Code · Use an Anthropic API key instead, or ask your admin to enable access

## 2026-08-02 06:56

Your organization has disabled Claude subscription access for Claude Code · Use an Anthropic API key instead, or ask your admin to enable access

## 2026-08-02 14:52

Your organization has disabled Claude subscription access for Claude Code · Use an Anthropic API key instead, or ask your admin to enable access

## 2026-08-02 22:56

STATUS: ALERT — Loki unreachable, review pass skipped.

## 2026-08-03 06:54

STATUS: ALERT — Loki unreachable, review pass skipped.

## 2026-08-03 14:53

STATUS: ALERT — Loki unreachable, review pass skipped.

## 2026-08-03 22:52

Your organization has disabled Claude subscription access for Claude Code · Use an Anthropic API key instead, or ask your admin to enable access

## 2026-08-04 06:53

Your organization has disabled Claude subscription access for Claude Code · Use an Anthropic API key instead, or ask your admin to enable access

## 2026-08-04 14:55

STATUS: ALERT — Loki unreachable, review pass skipped.

## 2026-08-04 22:56

STATUS: ALERT — Loki unreachable, review pass skipped.

## 2026-08-05 06:54

STATUS: ALERT — Loki unreachable, review pass skipped.

## 2026-08-05 14:56

STATUS: ALERT — Loki unreachable, review pass skipped.

## 2026-08-05 22:55

STATUS: ALERT — Loki unreachable, review pass skipped.

## 2026-08-14 22:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-15 06:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-15 14:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-15 22:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-16 06:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-16 14:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-16 22:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-17 06:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-17 14:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-17 22:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-18 06:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-18 14:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-18 22:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-19 06:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-20 09:24

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-20 22:27

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-20 22:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-21 06:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-21 14:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-21 22:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-22 06:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-22 14:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-22 22:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-23 06:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-23 14:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-23 22:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-24 06:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-24 14:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-24 22:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-25 06:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-25 14:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-25 22:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-26 06:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-26 14:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-26 22:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-27 06:53

STATUS: ALERT — SOC query endpoint unreachable; review skipped.

## 2026-08-27 14:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-27 22:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-28 06:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-28 14:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-28 22:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-29 06:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-29 14:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-29 22:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-30 06:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-30 14:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-30 22:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-31 06:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-31 14:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-08-31 22:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-01 06:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-01 14:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-01 22:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-02 06:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-02 14:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-02 22:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-03 06:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-03 14:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-03 22:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-04 06:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-04 14:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-04 22:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-05 06:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-05 14:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-05 22:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-06 06:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-06 14:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-06 22:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-07 06:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-08 07:48

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-08 22:23

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-08 22:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-09 06:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-09 14:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-09 22:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-10 06:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-10 14:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-10 22:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-11 06:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-11 14:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-12 16:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-12 22:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-13 06:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-13 14:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-13 22:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-14 06:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-14 14:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-15 02:14

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-15 06:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-16 06:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-16 14:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-16 22:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-17 09:43

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-17 14:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-17 22:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-18 06:54

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-18 14:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-18 22:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-19 06:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-20 15:15

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-20 22:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-21 06:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-21 14:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-21 22:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-22 06:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-22 23:04

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-24 03:26

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-24 06:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-24 14:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-24 22:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-25 06:53

STATUS: ALERT — SOC query failed during review; analyst pass skipped.

## 2026-09-25 14:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-25 22:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-26 06:57

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-26 14:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-26 22:56

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-27 06:52

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-27 14:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-27 22:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-28 06:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-28 14:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-28 22:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-29 06:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-29 14:53

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-29 22:55

STATUS: ALERT — SOC query failed during review; analyst pass skipped.

## 2026-09-30 06:55

STATUS: ALERT — analyst authentication unavailable; run `claude auth login`.

## 2026-09-30 14:56

STATUS: ALERT — SOC query failed during review; analyst pass skipped.
