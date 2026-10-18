# ft_ping

`ft_ping` is a small C implementation of `ping`. It sends ICMP Echo Requests to
an IPv4 host and reports replies, round-trip times, and packet statistics.

## Requirements

- Linux
- GCC
- GNU Make
- Permission to open a raw ICMP socket (run as root or grant the executable
  `CAP_NET_RAW`)

## Build

Build the executable in the project directory:

```sh
make
```

This creates `ft_ping`. To remove build files, run `make clean`; to remove both
build files and the executable, run `make fclean`.

## Usage

```text
sudo ./ft_ping [OPTION...] HOST
```

`HOST` can be a hostname or an IPv4 address. For example, send four requests to
the local machine:

```sh
sudo ./ft_ping --count 4 127.0.0.1
```

Without `--count`, requests continue until interrupted with `Ctrl+C`. The
program prints each reply and, when it stops, packet-loss and round-trip
statistics.

## Options

| Short | Long | Description |
| --- | --- | --- |
| `-c N` | `--count N` | Stop after sending `N` packets. |
| `-i N` | `--interval N` | Wait `N` seconds between packets. |
|  | `--ttl N` | Set the IP time-to-live to `N`. |
| `-W N` | `--linger N` | Wait an additional `N` seconds for a reply to the final packet. |
| `-v` | `--verbose` | Print the ICMP identifier and details for received ICMP errors. |
| `-q` | `--quiet` | Suppress individual reply lines; the final statistics are still printed. |
| `-?` | `--help` | Show the full help message. |
|  | `--usage` | Show a short usage message. |

Numeric option values must be integers from 1 to 255. The default interval is
1 second, the default TTL is 255, and the default linger time is 10 seconds.

This implementation supports IPv4 ICMP Echo Requests; it is not a full
replacement for every platform's `ping` utility or its options.
