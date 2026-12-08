DIRETORIOS = 01_kernel_processos 02_escalonamento 03_memoria_virtual 04_concorrencia 05_deadlocks
all:
	@for d in $(DIRETORIOS); do $(MAKE) -C $$d || exit $$?; done
clean:
	@for d in $(DIRETORIOS); do $(MAKE) -C $$d clean || exit $$?; done
.PHONY: all clean
