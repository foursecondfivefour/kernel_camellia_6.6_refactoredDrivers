# Refactored drivers

This directory is for clean rewrites of camellia drivers. Each driver is kept as a complete directory with its Makefile, sources and headers.

## Current entries

- `camellia_cpumaxfreq/` — changed relative to the vendor version. The `/proc/cpumaxfreq` name, `0444` permissions and output format are preserved. This is a cleanup, not a completed full rewrite.

## Not included

- `camellia_fs1815/` is not a refactored driver yet. The vendor copy remains under `downloaded_drivers/`; no rewrite or test PASS is claimed.

The vendor copy of `camellia_cpumaxfreq` has been restored under `downloaded_drivers/`. New refactored versions should be placed here as complete driver directories, with a non-empty diff against the vendor sources and the required build/test evidence.

Validation status for `camellia_cpumaxfreq`: checkpatch and a temporary userspace ABI harness passed. A full kernel build and on-device testing are still required.
