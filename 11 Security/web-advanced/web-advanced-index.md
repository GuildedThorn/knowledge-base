---
summary: "Index of advanced web application vulnerability notes beyond the basic OWASP Top 10 checklist."
status: active
tags: [security, web, index]
private: false
---

# Web-Advanced - Index

## Purpose

Index of advanced web application vulnerability notes beyond the basic OWASP Top 10 checklist.

## Notes

- [[11 Security/web-advanced/graphql-api-security|GraphQL API Security]] - GraphQL security failures cluster around authorization, introspection exposure, batching abuse, expensive queries, and resolver injection.
- [[11 Security/web-advanced/http-request-smuggling|HTTP Request Smuggling]] - Parser desynchronization between front-end and back-end HTTP components.
- [[11 Security/web-advanced/insecure-deserialization|Insecure Deserialization]] - Unsafe object reconstruction and gadget-chain risk.
- [[11 Security/web-advanced/jwt-attacks|JWT Attacks]] - JWT signing, validation, and claim abuse.
- [[11 Security/web-advanced/oauth-oidc-saml-attacks|OAuth, OIDC, and SAML Attacks]] - OAuth/OIDC/SAML bugs usually come from trust-boundary mistakes in redirect validation, token validation, metadata, and assertion handling.
- [[11 Security/web-advanced/prototype-pollution|Prototype Pollution]] - JavaScript object prototype mutation as an application attack surface.
- [[11 Security/web-advanced/ssrf|Server-Side Request Forgery]] - Server-side request abuse against internal services and cloud metadata.
- [[11 Security/web-advanced/server-side-template-injection|Server-Side Template Injection]] - SSTI occurs when user input is interpreted as server-side template code instead of data, often escalating to server compromise.

## Related

- [[11 Security/Research Library|Research Library]]
- [[01 Maps/Security Map]]
- [[01 Maps/Security Map|11-security]]
