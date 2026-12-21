# Specification of Configuration Files

Configuration Files format specification document.

Comments should start with the `#` symbol, inline comments are forbidden.

## 01. General configuration

The general configuration file is named `ep3.cfg` and ideally it should be located next to `ep3.ldr` executable file, although, depending on the search path priorities, it could also be placed elsewhere. The configuration file is loaded once when the phone starts up.

```cfg
# Dynamic and maximum number of entities within the global symbol library.
# This includes service inner entries, system entries and symbols added from .so libraries.
# Each symbol occupies 8 bytes for its 32-bit FNV1A32 hash and 32-bit value.
max_def 1024

# The maximum number of executables of all types running in the system simultaneously.
# Dynamic .so libraries are also considered separate executables.
max_exe 8

# The maximum number of environment variables.
max_env 8

# Extra directories to search .so libraries (trailing slash optional, up to 3 path).
libpath /a/elf /b/elf /c/elf

# Autorun entries.
# autorun <path> [event] [args...]
autorun /a/elf/hello.elf 0xA000A000 hello world
autorun /a/elf/world.elf
```

## 02. Executable configuration

Before loading an executable file into RAM and execute it, check for a configuration file named `executable_filename.extension.cfg`, and if the config file exists and is not empty, its parameters must override the default ones.

```cfg
# The address at which the executable code will be loaded.
# Should be 4-byte aligned.
addr_load 0x03FC0000

# Save (clone copy) original memory block from `addr_load` before loading.
addr_save 1

# Set address bit for Thumb architecture and other.
addr_bit 1

# Override default event base.
ev_base 0xA0000000
```
