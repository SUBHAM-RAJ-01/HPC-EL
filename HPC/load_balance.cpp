#include <mpi.h>
#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <fstream>
#include <algorithm>

using namespace std;

// Simulate irregular workload - different tasks take different times
double simulate_task(int task_id) {
    double work = 0.0;
    int iterations = 100000 * (1 + (task_id % 5)); // Varying workload
    for (int i = 0; i < iterations; i++) {
        work += sqrt(i * 1.0 + task_id);
    }
    return work;
}

// Static mapping: divide tasks equally among processes
void static_mapping(int rank, int size, int total_tasks, vector<double>& times) {
    int tasks_per_proc = total_tasks / size;
    int start_task = rank * tasks_per_proc;
    int end_task = (rank == size - 1) ? total_tasks : start_task + tasks_per_proc;
    
    double start_time = MPI_Wtime();
    for (int i = start_task; i < end_task; i++) {
        simulate_task(i);
    }
    double end_time = MPI_Wtime();
    double exec_time = end_time - start_time;
    
    MPI_Gather(&exec_time, 1, MPI_DOUBLE, times.data(), 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
}

// Dynamic mapping: master-worker model
void dynamic_mapping(int rank, int size, int total_tasks, vector<double>& times) {
    double start_time = MPI_Wtime();
    
    if (rank == 0) {
        // Master process
        int next_task = 0;
        int completed = 0;
        
        // Send initial tasks to all workers
        for (int worker = 1; worker < size && next_task < total_tasks; worker++) {
            MPI_Send(&next_task, 1, MPI_INT, worker, 0, MPI_COMM_WORLD);
            next_task++;
        }
        
        // Distribute remaining tasks dynamically
        while (completed < total_tasks) {
            MPI_Status status;
            int dummy;
            MPI_Recv(&dummy, 1, MPI_INT, MPI_ANY_SOURCE, 1, MPI_COMM_WORLD, &status);
            completed++;
            
            if (next_task < total_tasks) {
                MPI_Send(&next_task, 1, MPI_INT, status.MPI_SOURCE, 0, MPI_COMM_WORLD);
                next_task++;
            } else {
                int stop_signal = -1;
                MPI_Send(&stop_signal, 1, MPI_INT, status.MPI_SOURCE, 0, MPI_COMM_WORLD);
            }
        }
    } else {
        // Worker processes
        while (true) {
            int task_id;
            MPI_Recv(&task_id, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            
            if (task_id == -1) break;
            
            simulate_task(task_id);
            int done = 1;
            MPI_Send(&done, 1, MPI_INT, 0, 1, MPI_COMM_WORLD);
        }
    }
    
    double end_time = MPI_Wtime();
    double exec_time = end_time - start_time;
    
    MPI_Gather(&exec_time, 1, MPI_DOUBLE, times.data(), 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
}

// Print ASCII bar chart
void print_bar_chart(const vector<double>& times, const string& title) {
    cout << "\n" << title << "\n";
    cout << string(60, '=') << "\n";
    
    double max_time = *max_element(times.begin(), times.end());
    int bar_width = 40;
    
    for (size_t i = 0; i < times.size(); i++) {
        int bar_len = (int)((times[i] / max_time) * bar_width);
        cout << "Process " << i << " |";
        cout << string(bar_len, '#');
        cout << " " << fixed << setprecision(4) << times[i] << "s\n";
    }
    cout << string(60, '=') << "\n";
}

// Calculate metrics
void calculate_metrics(const vector<double>& times, int size) {
    double total = 0, max_time = 0, min_time = times[0];
    
    for (double t : times) {
        total += t;
        max_time = max(max_time, t);
        min_time = min(min_time, t);
    }
    
    double avg_time = total / size;
    double efficiency = (avg_time / max_time) * 100;
    double imbalance = ((max_time - min_time) / max_time) * 100;
    
    cout << "\nMetrics:\n";
    cout << "  Total Time: " << fixed << setprecision(4) << max_time << "s\n";
    cout << "  Average Time: " << avg_time << "s\n";
    cout << "  Max Time: " << max_time << "s\n";
    cout << "  Min Time: " << min_time << "s\n";
    cout << "  Efficiency: " << setprecision(2) << efficiency << "%\n";
    cout << "  Load Imbalance: " << imbalance << "%\n";
}

// Export to CSV
void export_csv(const vector<double>& static_times, const vector<double>& dynamic_times, const string& filename) {
    ofstream file(filename);
    file << "Process,Static_Time,Dynamic_Time\n";
    for (size_t i = 0; i < static_times.size(); i++) {
        file << i << "," << static_times[i] << "," << dynamic_times[i] << "\n";
    }
    file.close();
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    
    int total_tasks = 100;
    vector<double> static_times(size), dynamic_times(size);
    
    // Create custom communicator for demonstration
    MPI_Group world_group, custom_group;
    MPI_Comm custom_comm;
    MPI_Comm_group(MPI_COMM_WORLD, &world_group);
    
    vector<int> ranks(size);
    for (int i = 0; i < size; i++) ranks[i] = i;
    MPI_Group_incl(world_group, size, ranks.data(), &custom_group);
    MPI_Comm_create(MPI_COMM_WORLD, custom_group, &custom_comm);
    
    // Run static mapping
    if (rank == 0) cout << "\n=== Running Static Mapping ===\n";
    MPI_Barrier(MPI_COMM_WORLD);
    static_mapping(rank, size, total_tasks, static_times);
    
    // Run dynamic mapping
    if (rank == 0) cout << "\n=== Running Dynamic Mapping ===\n";
    MPI_Barrier(MPI_COMM_WORLD);
    dynamic_mapping(rank, size, total_tasks, dynamic_times);
    
    // Display results on master
    if (rank == 0) {
        cout << "\n" << string(60, '*') << "\n";
        cout << "LOAD BALANCING ANALYSIS RESULTS\n";
        cout << string(60, '*') << "\n";
        
        print_bar_chart(static_times, "STATIC MAPPING - Execution Times");
        calculate_metrics(static_times, size);
        
        print_bar_chart(dynamic_times, "DYNAMIC MAPPING - Execution Times");
        calculate_metrics(dynamic_times, size);
        
        export_csv(static_times, dynamic_times, "results.csv");
        cout << "\nResults exported to results.csv\n";
    }
    
    MPI_Group_free(&custom_group);
    MPI_Comm_free(&custom_comm);
    MPI_Finalize();
    return 0;
}
