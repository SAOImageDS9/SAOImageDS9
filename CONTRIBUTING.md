# Contributing to SAOImageDS9

SAOImageDS9 is maintained by a small team at the Chandra X-ray Center, and it
is used every day by astronomers, observatories and data centers. We welcome
help from the people who use it. Please read this page before you open a pull
request.

## Start with an issue, not a pull request

Before you write any code, open an issue (or comment on an existing one) and
introduce yourself. Tell us:

- **Who you are, and how you use DS9.** Are you an astronomer, a student, an
  instrument or pipeline developer, someone at a data archive?
- **Why this problem matters to you.** Does it affect your day-to-day work,
  your research, your observatory's software, your students? What are you
  trying to do that DS9 gets in the way of?
- **What you propose to change**, in a sentence or two, before you write it.

This isn't a formality. DS9 is a large, old code base with a lot of
non-obvious behavior, and a short discussion first usually saves everyone
time: we can tell you whether a change is wanted, whether it is already being
worked on, and where in the code it belongs. Wait for a maintainer to reply
before you start on anything substantial.

Small, obvious fixes (a typo in the documentation, a broken link) don't need
an issue first.

## Pull requests we will close

We don't have the time to review changes that nobody who uses DS9 asked for.
Pull requests from people with no stake in astronomy, astrophysics or the
software that supports them, whose aim is to add commits to their GitHub
profile across many projects, will be **closed without comment**. That
includes:

- pull requests with no prior issue or discussion, from someone who has never
  engaged with the project;
- drive-by cosmetic changes: reformatting, renaming, reordering includes,
  "modernizing" code, fixing compiler warnings or spelling in code comments,
  with no user-facing problem behind them;
- changes to the vendored third-party packages (`tcl9.0/`, `tk9.0/`, `ast/`,
  `openssl/` and the rest listed in [`Manifest.md`](Manifest.md)). Fixes to
  those belong upstream;
- bulk or automated changes produced by tools, bots or code generators,
  submitted without evidence that the author has built DS9 and tested the
  change.

If your pull request was closed and you think that was a mistake, open an
issue and tell us why the change matters to your work.

## If you do open a pull request

- Link the issue it resolves.
- Keep it focused: one problem per pull request.
- Say how you tested it: which platform, what data, what you did in DS9 to see
  the change working. DS9 builds from the top-level directory with
  `unix/configure && make` (use `macos/` or `win/` in place of `unix/` on
  those platforms).
- Be prepared to answer questions about the change. You are responsible for
  every line you submit, whatever tools helped you write it.

## Reporting bugs and requesting features

Bug reports and feature requests are welcome from anyone, and they are one of
the most useful things you can contribute. Open an issue with the DS9 version
(`ds9 -version`), your platform, and, if you can, a file and the steps that
reproduce the problem.

For security problems, see [`SECURITY.md`](SECURITY.md). For general help
using DS9, email **ds9help@cfa.harvard.edu**.

## License

By contributing, you agree that your contributions are licensed under the
same terms as SAOImageDS9 (see [`README.md`](README.md)).
