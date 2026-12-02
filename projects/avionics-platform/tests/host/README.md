# Host tests

These generic GCC tests run on the development PC with a host C compiler. Run them with `make test-gcc` from the project root. They verify only
portable logic: bit packing, validation, parity, FIFO behaviour and interface
compileability. They do not prove timing, electrical compliance or target
integration.

Requirements-based test markers use IDs such as `TEST-A429-001`. The traceability
checker scans these markers in `.c`, `.h` and `.py` test sources and compares them with `process/requirements/traceability.csv`.
