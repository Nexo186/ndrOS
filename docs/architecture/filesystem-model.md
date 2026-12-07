# Filesystem model

**Status:** interface stubs only. A3 builds the RAM filesystem; A4 adds
persistence.

## Current state

- 32-bit legacy: `fs/filesystem.c` mounts an empty volatile root. Create,
  open, read, write, mkdir, and remove all return failure honestly.
- 64-bit: `arch/x86_64/filesystem.c` ports the same interface (empty root,
  honest failures) so the shell command surface matches.
- `ls` reports an empty in-memory root; `mkdir`, `cd`, and `cat` say they are
  not implemented.
- There is no disk backend in either kernel.

## A3: RAM filesystem and VFS

The first useful filesystem is volatile and lives in RAM.

### Objects

```
superblock  - the mounted filesystem instance
node        - file, directory, or device (inode equivalent)
dentry      - name -> node binding in a parent directory
file        - an open handle: node, offset, flags, refcount
```

Linux's `superblock / inode / dentry / file` layering is the model to study.
ndrOS can collapse dentry into node initially if that keeps the code simple,
but the separation of *names* from *objects* is worth keeping.

### Operations

```
node_ops:  create, remove, mkdir, rmdir, lookup, read, write, readdir, stat
file_ops:  open, close, read, write, seek, flush
```

Errors are explicit and negative (`-ENOENT`, `-ENOSPC`, `-EINVAL`-style
constants defined by ndrOS). The shell must never print success when the
operation failed.

### Paths

- Absolute paths only at first; `cd` can add a current directory later.
- Normalize `.`, `..`, and repeated slashes.
- Bounded path length and bounded component count.

### Shell surface

`ls`, `mkdir`, `cd`, `pwd`, `cat`, `write`, `rm` - with real behavior and
honest errors. Contents persist across commands but disappear on reboot,
which the shell and docs must say plainly.

### Test hooks

- Scripted transcript: create, list, read, overwrite, remove, invalid paths,
  capacity errors.
- Empty files, nested directories, and path normalization cases.

## A4: Persistent storage

- Block device interface: `read_sector`, `write_sector`, with bounds checks
  and timeouts.
- A driver for the disk controller the VirtualBox guest exposes.
- Partition parsing (raw image first; MBR/GPT as a bounded feature).
- Filesystem choice: FAT32 read-only first, or a deliberately simple ndrFS
  with a versioned on-disk format. Either way, document the format.
- Mount table and flush semantics; disposable disk images for tests.

### Test hooks

- Format, mount, create nested directories, write text and binary files,
  reboot, remount, verify bytes.
- Reject corrupt or out-of-range metadata without overwriting disk contents.

## Non-goals

- Journaling, permissions, quotas, and networking filesystems.
- POSIX fidelity: ndrOS defines its own VFS behavior.

## Inspiration

Linux VFS is the reference for layering and lifetime/refcount ideas; ext2 is
the reference for a simple on-disk layout. Neither is a requirement. See
[../research/linux-inspirations.md](../research/linux-inspirations.md).
