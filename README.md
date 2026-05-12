FA(1) - General Commands Manual

# NAME

**fa** - run finite automata

# SYNOPSIS

**fa**
\[**-aqv**]
*file.fa*
\[*input*]
\[*output*]

# DESCRIPTION

**fa**
runs the finite automaton described in
*file.fa*,
using either standard input or the content of the
*input*
file (if specified) as its input.
The finite state machine's output is written to standard output or into the
*output*
file, if specified.
**fa**
will silently rewrite the
*output*
file.

The options are as follows:

**-a**

> Write the parsed automaton description to stdout and exit.

**-q**

> Run quietly: do not emit any of the machine's output.

**-v**

> Run verbosely: write the tick and every instruction used to stderr.

# EXIT STATUS

If the automaton halts in an accepting state,
**fa**
returns zero.
Otherwise, a nonzero value is returned to indicate that either an error
has occured, or that the machine has halted in a non-accepting state.

# EXAMPLES

OpenBSD 7.9 - May 12, 2026 - FA(1)
