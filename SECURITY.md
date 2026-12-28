# Security

SAOImageDS9 is maintained by a small team. We take security problems seriously
and fix them, but we can't run a formal disclosure process. Please read this
before you report one.

## Reporting a problem

Email **ds9help@cfa.harvard.edu** with a description and, if you can, a file or
steps that reproduce it. Opening a public GitHub issue is fine too, if you're
comfortable with the problem being public.

## What to expect

- We fix confirmed problems in the next release, as our resources allow.
- We fix only the current development line. We don't patch older releases;
  upgrading is the fix.
- We don't coordinate embargoes, request CVEs or publish advisories. You're
  free to do any of these yourself, and to publish on your own schedule. Giving
  users some time to upgrade after a fix is released is appreciated, but it's
  up to you.

## Working as intended

DS9 is a scriptable tool, and some of its inputs are programs, not data. These
run commands by design, so loading one from an untrusted source is like running
a script from an untrusted source:

- region files (the `callback` property)
- backup files
- analysis files and analysis commands
- commands received over XPA and SAMP, and the `-source` and `-tcl` options

Problems in these are not security bugs. A problem where loading *data* runs
code, such as a FITS image, a table or a catalog, is one, and we'd like to hear
about it.
