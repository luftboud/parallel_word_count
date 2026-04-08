import subprocess
import matplotlib.pyplot as plt

def efficiency_acceleration_calculation(sequential_time: int, time_value: int, streams1: int, streams2: int):
    """
    Function calculates parallelization efficiency coefficient
    :param sequential_time: sequential task execution time
    :param time_value: execution time for certain streams
    :param streams1: streams
    :param streams2: streams
    :return: float
    """
    acceleration = sequential_time / time_value
    efficiency = acceleration / (streams1 + streams2)
    return efficiency

def run_parallelization_factor(num_streams: list, config: str, executable: str):
    """
    Calculates parallelization and plots graphs for it.

    :param num_streams: list, number of streams used
    :param config: str, path to config file
    :param executable: str, path to executable
    """
    results = {}

    for merge in num_streams:
        for index in num_streams:
            print(f"Running index={index}, merge={merge}")

            with open(config, "r", encoding="utf-8") as f:
                lines = f.readlines()

            new_lines = []
            for line in lines:
                if line.startswith("indexing_threads"):
                    new_lines.append(f"indexing_threads={index}\n")
                elif line.startswith("merging_threads"):
                    new_lines.append(f"merging_threads={merge}\n")
                else:
                    new_lines.append(line)

            with open(config, "w", encoding="utf-8") as f:
                f.writelines(new_lines)

            result = subprocess.run([executable, "../" + config], capture_output=True, text=True, cwd="scripts", check=False)
            result_execution = result.stdout.strip().split("\n")

            total_time = None
            for line in result_execution:
                if "Total=" in line:
                    total_time = int(line.split("Total=")[1])
                    break

            if total_time is not None:
                results[(index, merge)] = total_time
            else:
                print("Time not found!")
                print(result.stdout)

    for merge in num_streams:
        x = []
        y = []

        for index in num_streams:
            time_value = results[(index, merge)]
            efficiency = efficiency_acceleration_calculation(results[(1, 1)], time_value, index, merge)
            x.append(index)
            y.append(efficiency)

        plt.figure()
        plt.plot(x, y, marker="o")
        plt.xlabel("Indexing threads")
        plt.ylabel("Efficiency")
        plt.title(f"Parallel efficiency (merge={merge})")
        plt.savefig(f"efficiency_merge_{merge}.png")
        plt.close()

run_parallelization_factor(
    [1, 4, 8, 10],
    "data/parallel.cfg",
    "../build/countwords_par",
)