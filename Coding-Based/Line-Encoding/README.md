# Question 1: Line Encoding Schemes in C++

Implements all line encoding schemes from Question 1 in their respective folders:

- `unipolar-polar/` — **Part (a):** Unipolar NRZ, Polar NRZ
- `nrz-bipolar/` — **Part (b):** NRZ, NRZ Inverted (NRZ-I), Bipolar (AMI)
- `manchester/` — **Part (c):** Manchester Encoding, Differential Manchester Encoding

## Compile & Run (Windows PowerShell / Linux)

```powershell
# Part (a)
cd unipolar-polar
g++ -std=c++11 main.cpp -o main.exe
.\main.exe

# Part (b)
cd ..\nrz-bipolar
g++ -std=c++11 main.cpp -o main.exe
.\main.exe

# Part (c)
cd ..\manchester
g++ -std=c++11 main.cpp -o main.exe
.\main.exe
```
