# How to run

Run the `aa_tester` file to run all the tests for the mandatory part of the project

```bash
./aa_tester
```

# Separate tests

You can also call `./aa_tester` + `test_file` to run only a specific part of the test:

```bash
./aa_tester builtins
```

```bash
./aa_tester pipes
```

```bash
./aa_tester redirects
```

```bash
./aa_tester extras
```

# Manual tests

The tester does **not** test everything.
There are some suggestions of manual test in the [manual_tests](manual_tests) folder
- [mandatory](manual_tests/mandatory)
- [heredoc](manual_tests/heredoc)
- [signals](manual_tests/signals)
- [not_mandatory](manual_tests/not_mandatory)

# Bonus

Moreover, there are tests for the `wildcards` part of the bonus:

```bash
./aa_tester wildcards
```

# Extra tests

Some mandatory tests are not included, like syntax errors and OS specific code.

You can run them like any other separate test:

```bash
./aa_tester syntax
```

```bash
./aa_tester os_specific
```
