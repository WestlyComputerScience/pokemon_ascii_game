westly_pokemon_game: main.o terrain_generator.o terrain_queue.o terrain_heap.o world_map.o trainer.o player.o trainer_heap.o input.o character.o csv_reader.o pokemon.o blackjack.o
		g++ main.o terrain_generator.o terrain_queue.o terrain_heap.o world_map.o trainer.o player.o trainer_heap.o input.o character.o csv_reader.o pokemon.o blackjack.o -o westly_pokemon_game -lncurses

main.o: main.cpp terrain_generator.h world_map.h trainer.h global_vars.h csv_reader.h blackjack.h
		g++ -Wall -Werror -g main.cpp -c

world_map.o: world_map.cpp world_map.h terrain_generator.h player.h trainer.h terrain_heap.h global_vars.h trainer_heap.h input.h csv_reader.h
		g++ -Wall -Werror -g world_map.cpp -c

terrain_generator.o: terrain_generator.cpp terrain_generator.h terrain_heap.h terrain_queue.h trainer.h global_vars.h player.h trainer_heap.h world_map.h
		g++ -Wall -Werror -g terrain_generator.cpp -c

terrain_queue.o: terrain_queue.cpp terrain_queue.h
		g++ -Wall -Werror -g terrain_queue.cpp -c
	
terrain_heap.o: terrain_heap.cpp terrain_heap.h global_vars.h
		g++ -Wall -Werror -g terrain_heap.cpp -c

character.o: character.cpp character.h
		g++ -Wall -Werror -g character.cpp -c

trainer.o: trainer.cpp trainer.h terrain_heap.h world_map.h global_vars.h player.h terrain_generator.h pokemon.h
		g++ -Wall -Werror -g trainer.cpp -c

trainer_heap.o: trainer_heap.cpp trainer_heap.h trainer.h
		g++ -Wall -Werror -g trainer_heap.cpp -c

player.o: player.cpp player.h terrain_generator.h global_vars.h
		g++ -Wall -Werror -g player.cpp -c

input.o: input.cpp input.h global_vars.h player.h trainer.h terrain_generator.h world_map.h pokemon.h blackjack.h
		g++ -Wall -Werror -g input.cpp -c

csv_reader.o: csv_reader.cpp csv_reader.h 
		g++ -Wall -Werror -g csv_reader.cpp -c

pokemon.o: pokemon.cpp pokemon.h world_map.h csv_reader.h
		g++ -Wall -Werror -g pokemon.cpp -c

blackjack.o: blackjack.cpp blackjack.h input.h player.h world_map.h
		g++ -Wall -Werror -g blackjack.cpp -c

clean: 
		rm -f *.o core westly_pokemon_game