# avr-halx
Hardware Abstraction Layer for AVR microcontrollers 

## Pre Reqs
- Have CMake installed 
- Make sure you have avr installed using your package manager of choice 

### Windows 
```
scoop install avr-gcc
``` 

### Linux 

```
sudo apt update
sudo apt install avr-gcc avr-libc
sudo apt install avrdude
```


Customize CMakeLists.txt to work with your microcontroller 

## Build
Use CMake 


```
mkdir build 
cd build 
cmake .. 
cmake --build . --target all 
```
- target all will cross compile all the src files in the examples directory 
- NOTE: on windows you might have to use  `cmake .. -G "MinGW Makefiles"`


## Usage 
Can use the `./examples` directory to make your implementations/starter code 

After compilation upload an example to the microcontroller 
```
cmake --build . --target upload_{example_name}
```
- ex: `cmake --build . --target upload_servo_example`



