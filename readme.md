# Lab work 8: Parallel word count - archives, Unicode
Authors (team): [Iia Maharyta](https://github.com/luftboud), [Vladyslav Danylyshyn](https://github.com/D-VLAD1), [Oksana Moskviak](https://github.com/okqsna) <br>
## Prerequisites
- GCC/CLANG
- Python 3.13
- Make
- CMake
- Boost
- Libarchive library
- Filesystem library
- cwchar for POSIX

### Compilation
````
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build . --config Release
````
### Installation
````
python3 -m venv .venv
source .venv/bin/activate
````
### Usage
#### Manual usage
```
cd build
./countwords_par ../data/<config_file>
```

#### Using Python script
````
cd scripts
python3 run_counting_parallel.py <num_of_executions> <flush_os_buffer>
````


### Important!
The report on the work and results is in the file [report_indexing_parallel.pdf](https://docs.google.com/document/d/1LzBBSXvNWGmYI3DBzGt_OXjtJk16CJYZ2mKzZif5tp8/edit?usp=sharing).
Files with results of indexation can be found via this [link](https://drive.google.com/drive/folders/11gq4jq-RGZ6_4EhfCuZuYfLTDqsXkt-o?usp=sharing)

### Results
#### Python script
Created a Python script to run `./countwords_seq`, recording the execution times for each of the operations(total, finding, reading, writing), calculating the minimum, average, and standard deviation of the execution times, and checking whether the parsing results converge. 

Inside `run_counting_parallel.py` are such  functions as `parse_arguments`, which gets the passed arguments for testing using argparse, `flush_os_buffers` — flushes OS buffers for Linux and MacOS, `measures_res` calculates minimal, average, standard deviation, `testing_parsing` — main logic of the script, which runs parsing a given number of times with flushing buffers or without, while recording the previously mentioned values — minimal, average, standard deviation, and outputting the results if the processing results converge.

#### Other results
The other results of the work, along with explanations, are in the [report_indexing_parallel.pdf](https://docs.google.com/document/d/1LzBBSXvNWGmYI3DBzGt_OXjtJk16CJYZ2mKzZif5tp8/edit?usp=sharing).
