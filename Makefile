all: console console_test desktop

console: Files/ZanbarBone80.cpp Console/CityOfThievesConsole

console_test: Files/ZanbarBone80.cpp Console/CityOfThievesConsoleTest

desktop: Files/ZanbarBone80.cpp Desktop/CityOfThievesDesktop

Console/CityOfThievesConsole: Console/CityOfThievesConsole.pro
	cd Console && qmake CityOfThievesConsole.pro && $(MAKE) release

Console/CityOfThievesConsoleTest: Console/CityOfThievesConsoleTest.pro
	cd Console && qmake CityOfThievesConsoleTest.pro && $(MAKE) debug

Desktop/CityOfThievesDesktop: Desktop/CityOfThievesDesktop.pro
	cd Desktop && qmake CityOfThievesDesktop.pro && $(MAKE) release

Files/ZanbarBone80.cpp:
	cd Files && ./FilesToFunctions.sh

zip:
	zip CityOfThieves.zip \
	  Console/CityOfThievesConsole \
	  Console/CityOfThievesConsoleTest \
	  Desktop/CityOfThievesDesktop

clean:
	cd Files && rm -f *.cpp *.h && git checkout getfile.cpp getfile.h
	cd Console && $(MAKE) clean
	cd Desktop && $(MAKE) clean

