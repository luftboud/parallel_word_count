"""
Python script for testing the results of counting words
"""
import argparse
import subprocess
import sys
import math

def parse_arguments():
    """
    Function parses arguments from the command line with argparse
    """
    parser = argparse.ArgumentParser(description="Parsing arguments for parsing task")
    parser.add_argument('executions_num', type=int, help='The number of program executions')
    parser.add_argument('flush_buffers', type=int, choices=[0, 1], help = "Flag which indicates if flushing of OS buffers is required")
    return parser.parse_args()


def flush_os_buffers():
    """
    Function performs flushing buffers
    :return: None
    """
    used_os = sys.platform
    if "linux" in used_os:
        path = ["sudo", "sh", "-c", "echo 3 > /proc/sys/vm/drop_caches"]
        subprocess.run(["sync"], check=False)
        subprocess.run(path, check=False)
    elif "darwin" in used_os:
        path = ["sudo", "/usr/sbin/purge"]
        subprocess.run(path, check=False)
    else:
        print("Flushing buffers is not supported for your OS")
    return None


def measures_res(data: list[int]):
    """
    Function finds minimum, average execution time and
    standard deviation for the operation

    :param data: list[int], results of time of executions for certain operations
    :return: dict
    """
    min_t = min(data)
    average_t = sum(data)/len(data)

    if len(data) > 1:
        standard_deviation_t = math.sqrt((sum((t - average_t) ** 2 for t in data)) / (len(data) - 1))
    else:
        standard_deviation_t = 0

    return {"min": min_t, "average": average_t, "deviation": standard_deviation_t}

def testing_counting(counting_script: str = "../build/countwords_par",
                    executions_num: int = 1,
                    flush_buffers: int = 0,
                    config_name: str = "../data/parallel.cfg"):
    """
    Function runs the parsing of meteorological file.

    :param counting_script: str, main C++ counting script
    :param executions_num: int, number of program executions to be made
    :param config_name: str, main name of configuration file for the parsing
    """
    executions_result = {i:{} for i in range(1, executions_num + 1)}
    executions_measures_result = {i:{"total": 0, "finding": 0, "reading": 0, "writing": 0} for i in range(1, executions_num + 1)}
    parsing_res_files = []

    with open(config_name, "r", encoding="utf-8") as f:
        config_file_res = f.readlines()

        for line in config_file_res:
            if "out" not in line:
                continue
            parsing_res_files.append(line.split("=")[1].strip().replace('"', ""))

    for e in range(1, executions_num + 1):
        if flush_buffers == 1:
            flush_os_buffers()

        result = subprocess.run([counting_script, config_name], capture_output=True, text=True, check=False)
        result_execution = result.stdout.strip().split("\n")

        if len(result_execution) != 4:
            continue

        executions_measures_result[e]["total"] = int(result_execution[0].split("Total=")[1])
        executions_measures_result[e]["finding"] = int(result_execution[1].split("Finding=")[1])
        executions_measures_result[e]["reading"] = int(result_execution[2].split("Reading=")[1])
        executions_measures_result[e]["writing"] = int(result_execution[3].split("Writing=")[1])

        for file in parsing_res_files:
            with open(file, "r", encoding="utf-8") as f:
                counting_file_res = f.readlines()
                curr_res_counting = {}

                for line in counting_file_res:
                    word, count = line.strip().rsplit(":", 1)
                    word = word.strip()
                    count = count.strip()

                    curr_res_counting[word] = int(count)

                executions_result[e][file] = curr_res_counting

    res_convergence = all(e_val == executions_result[1] for e_val in executions_result.values())

    if res_convergence:
        total, writing, finding, reading = [], [], [], []

        for _, e_val in executions_measures_result.items():
            total.append(e_val["total"])
            finding.append(e_val["finding"])
            reading.append(e_val["reading"])
            writing.append(e_val["writing"])

        measures_results = [measures_res(total), measures_res(finding), measures_res(reading), measures_res(writing)]
        for i, m in enumerate(measures_results):
            res_output = (
                f'{m["min"]}\n'
                f'{m["average"]}\n'
                f'{m["deviation"]}'
            )

            if i != len(measures_results) - 1:
                res_output += "\n"

            print(res_output)
    else:
        print("Error happened, results are not the same for each execution")

    return executions_measures_result

if __name__ == "__main__":
    args = parse_arguments()
    execution_res = testing_counting(executions_num=int(args.executions_num), flush_buffers=int(args.flush_buffers))