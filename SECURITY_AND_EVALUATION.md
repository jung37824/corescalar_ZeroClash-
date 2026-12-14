# Security & On-Request Evaluation Binary Policy

To protect pending patent intellectual property prior to formal patent publication, CoreScalar Inc. distributes compiled SDK binaries strictly through an **on-request corporate evaluation pipeline**.

## 1. What Is Public vs. Issued On Request

| Artifact | Public GitHub Repository | Corporate PoC Evaluation Package (On Request) |
| :--- | :---: | :---: |
| Benchmark Results & Charts | Included | Included |
| Public C99 Header (`corescalar_nav.h`) | Included | Included |
| C / C++ / Python / C# Integration Templates | Included | Included |
| Compiled Binary (`libcorescalar_nav.so` / `.dll`) | **Not Hosted** | **Individually Issued (AES-256 Encrypted)** |
| Proprietary Engine Source Code | **Not Hosted** | **Not Disclosed** |

## 2. Evaluation Binary Controls
Every evaluation package issued for corporate PoC includes:
* **Encryption & Integrity:** AES-256 encrypted archive (`7z` or `zip`) paired with a SHA-256 checksum file (`*.sha256`).
* **Delivery Mode Options:**
  * `SPLIT_PASSWORD` (default for enterprise/defense): Encrypted archive and extraction password delivered via separate channels.
  * `ALL_IN_ONE` (optional for rapid PoC): Single delivery bundle with extraction guide.
* **Embedded Evaluation Guardrails:**
  * UTC expiration date (default: 30 days, returns `CS_ERR_EVAL_EXPIRED = -4` upon expiry)
  * Agent capacity limit (default: 2,000 agents, returns `CS_ERR_EVAL_LIMIT = -5`)
  * Cumulative step limit (default: 100,000 ticks, returns `CS_ERR_EVAL_TICKS = -6`)
* **Unique Organization Serial:** Each issued binary is bound to a unique organization-specific serial identifier for technical support and auditability.

## 3. Standard 2-Week Corporate PoC Workflow
1. **Request Submission:** Email `contact@corescalar.com` with target OS/architecture, use case, and company contact details (see `docs/EVALUATION_REQUEST_TEMPLATE.md`).
2. **Package Issuance (1 Business Day):** Receive your encrypted evaluation bundle and SHA-256 verification checksum.
3. **10-Minute Integration Check:** Run `examples/python/quickstart_python.py` or link `libcorescalar_nav.so` into your C/C++/C# loop.
4. **Custom Scenario Benchmarking:** Evaluate collision rate, latency, memory footprint, and smoothness on your internal maps/logs.
5. **Commercial Licensing / Custom Build:** Upon PoC pass, request commercial licensing or target-specific builds (Windows x64, ARM64/Jetson, macOS, static libraries).
