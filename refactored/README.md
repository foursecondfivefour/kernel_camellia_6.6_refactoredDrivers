# Refactored drivers

This directory is for clean rewrites of camellia drivers. Each driver is kept as a complete directory with its Makefile, sources and headers.

## Current entries

- `camellia_cpumaxfreq/` — refactored in PR #3. The `/proc/cpumaxfreq` ABI and `0444` permissions are preserved.
- `camellia_fs1815/` — marked as rewritten in `drivers6.6.md`; the complete driver directory is kept here.

The original organized copies remain under `downloaded_drivers/` for comparison and so that the paths in `downloaded_drivers/modules.csv` remain valid. New refactored versions should be placed here as complete driver directories.
