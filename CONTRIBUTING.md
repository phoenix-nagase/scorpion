# Contributing to Scorpion

Write C from your own disc's assembly. Keep extracted assets, binaries,
generated assembly, listings and retail diffs out of Git, issues and pull
requests. Describe mismatches in words. Do not copy code from other
decompilations or Sony SDK sources, headers or examples.

Use a public handle and a no-reply address for both author and committer.
Keep personal names, hostnames, local paths, secrets and private workflow
details out of files and commit messages. Configure Stagecoach's private
term list outside the repository as described in [audit.py](tools/audit.py).

Follow the [build instructions](README.md), stage the intended files and
review the staged diff. Run these checks before committing and again
before pushing.

```sh
make verify
.venv/bin/python tools/tags.py --lint
.venv/bin/python tools/audit.py . tools
```

The executable must match byte for byte. Resolve all audit failures.
The audit reads tracked files from the working tree, so review any
differences between the index and those files. It also checks local
commits before publication. CI checks both repositories on pushes and
pull requests. Only the local run has your private term list.
