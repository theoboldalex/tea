# c-tree

tree - print a directory hierarchy as an indented list

## Synopsis

    tree [dir]

## Description

tree recursively lists the contents of *dir*, or the current directory if
none is given, one entry per line. Each level of depth is indented by two
spaces.

Hidden files are listed. Symbolic links are listed but not followed. The
directories .git, node_modules and vendor are listed but not entered; this
list is set at compile time in the source. Entries appear in the order the
directory returns them and are not sorted.

Directories are shown in colour when standard output is a terminal.

## Environment

**NO_COLOR** - if set, colour is never used.

## Exit status

0 on success. 1 on a usage error or if any entry could not be read.

## Installation

Edit the Makefile to match your local setup (tree is installed into the
/usr/local namespace by default), then run as root:

    make clean install

## See also

find(1), ls(1)
