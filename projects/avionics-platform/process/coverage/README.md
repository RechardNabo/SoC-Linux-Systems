# Coverage workspace

Initial coverage target: host builds of the portable codec and ring buffer.

Suggested GCC host flow once the modules stabilise:

```sh
gcc -std=c99 -O0 --coverage -Ifirmware/protocols/arinc429/include \
    tests/host/test_a429.c firmware/protocols/arinc429/src/a429.c -o build/test_a429_cov
./build/test_a429_cov
gcov firmware/protocols/arinc429/src/a429.c
```

MC/DC measurement requires newer compiler support or specialised tooling. Do not
claim MC/DC unless the tool output and analysis demonstrate it.
