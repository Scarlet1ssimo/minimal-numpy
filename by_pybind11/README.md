## Preparation

```shell
sudo apt install python3-pybind11 
sudo apt install pybind11-dev # Optional: for development headers
```

## Build

```shell
python3 setup.py build_ext --inplace
```

## Run

```shell
python3 test.py
objdump -d minimal*.so | grep vaddpd -n50 # Verify AVX usage
```
