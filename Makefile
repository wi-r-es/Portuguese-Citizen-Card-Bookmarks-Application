deps:
	chmod +x install_dependencies.sh
	./install_dependencies.sh
	mkdir -p users/images
	mkdir -p build 

run:
	bash -c 'source .env && ./bookmarks'


build: clean
	g++ -Wall -o bookmarks main.cpp bookmarks.cpp database.cpp users.cpp securekey.cpp -lpteidlib -lpqxx -lpq -lsodium

generatepepper:
	head -c 32 /dev/urandom | xxd -p -c 32

clean:
	rm -f bookmarks
