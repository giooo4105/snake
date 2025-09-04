all:
	 g++ snake.cpp -Ilibraries/allegro/include/ -L libraries/allegro/lib/ -lalleg -o snake

run:
	 LD_LIBRARY_PATH=libraries/allegro/lib/ ./snake
	
clean:
	rm snake
