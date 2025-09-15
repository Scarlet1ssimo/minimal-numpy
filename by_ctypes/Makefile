minimal_numpy.so: minimal_numpy.c
	$(CC) -shared -o minimal_numpy.so -fPIC minimal_numpy.c -O3 -march=native

run: minimal_numpy.so minimal_numpy.py
	python3 minimal_numpy.py
	objdump -d minimal_numpy.so | grep vaddpd