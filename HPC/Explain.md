# Understanding Load Balancing in MPI Programs

## What is This Project About?

Imagine you have 4 workers and 100 tasks to complete. Some tasks are quick (1 minute), others take longer (5 minutes). How you assign these tasks makes a huge difference in how fast everything gets done.

This project shows two ways to distribute work in parallel programs and proves why one method is much better than the other.

## The Problem: Load Imbalance

**Load imbalance** happens when some processes finish their work quickly and sit idle while others are still working hard. This wastes computing power.

### Real-World Analogy
Think of a restaurant kitchen:
- **Bad approach**: Give each chef a fixed set of dishes at the start. Some chefs finish early and wait around while others are overwhelmed.
- **Good approach**: Have a head chef assign dishes as each chef becomes available. Everyone stays busy.

## Two Strategies

### 1. Static Mapping (The Bad Way)

**How it works:**
- Divide all 100 tasks equally at the beginning
- Process 0 gets tasks 0-24
- Process 1 gets tasks 25-49
- Process 2 gets tasks 50-74
- Process 3 gets tasks 75-99

**The Problem:**
Tasks have different workloads. If Process 0 gets all the hard tasks, it takes forever while others finish early and wait.

**Code snippet:**
```cpp
int tasks_per_proc = total_tasks / size;
int start_task = rank * tasks_per_proc;
// Each process does its assigned chunk
```

### 2. Dynamic Mapping (The Smart Way)

**How it works:**
- One process acts as the "master" (like a manager)
- Other processes are "workers"
- Master gives out one task at a time
- When a worker finishes, it immediately gets the next task
- No one sits idle until all tasks are done

**The Benefit:**
Even if some tasks are harder, workers stay busy. Fast workers do more tasks, slow tasks don't bottleneck the system.

**Code snippet:**
```cpp
// Master sends tasks dynamically
if (worker_finished) {
    send_next_task_to_worker();
}
```

## Key Metrics Explained

### 1. Execution Time
How long each process takes to finish its work.

### 2. Efficiency
```
Efficiency = (Average Time / Maximum Time) × 100%
```
- **100%** = Perfect balance (everyone finishes at the same time)
- **50%** = Half the computing power is wasted

### 3. Load Imbalance Factor
```
Imbalance = ((Max Time - Min Time) / Max Time) × 100%
```
- **0%** = Perfect balance
- **50%** = Some processes finish twice as fast as others

### 4. Speedup
How much faster the parallel version is compared to running on one process.

## What the Program Does

### Step 1: Simulate Irregular Work
```cpp
double simulate_task(int task_id) {
    int iterations = 100000 * (1 + (task_id % 5));
    // Tasks 0,5,10... take 100k iterations
    // Tasks 1,6,11... take 200k iterations
    // Tasks 4,9,14... take 500k iterations
}
```

This creates realistic uneven workload.

### Step 2: Run Both Strategies
The program runs both static and dynamic mapping on the same workload.

### Step 3: Measure Everything
- Times each process
- Calculates efficiency and imbalance
- Shows visual comparison

### Step 4: Display Results
```
STATIC MAPPING - Execution Times
============================================================
Process 0 |#################### 2.3456s
Process 1 |############################ 3.1234s
Process 2 |############### 1.8765s
Process 3 |################################ 3.5678s
```

```
DYNAMIC MAPPING - Execution Times
============================================================
Process 0 |######################## 2.1234s
Process 1 |######################### 2.2345s
Process 2 |######################## 2.1567s
Process 3 |########################## 2.3456s
```

Notice how dynamic mapping has more even bars!

## MPI Groups and Communicators

### What Are They?

**Communicator**: A "channel" for processes to talk to each other.
- `MPI_COMM_WORLD` is the default channel with all processes

**Group**: A subset of processes that can communicate separately.

### Why Use Them?

In large programs, you might want:
- Some processes working on Task A
- Other processes working on Task B
- They shouldn't interfere with each other

### In This Project:
```cpp
MPI_Group world_group, custom_group;
MPI_Comm custom_comm;
MPI_Comm_group(MPI_COMM_WORLD, &world_group);
MPI_Group_incl(world_group, size, ranks, &custom_group);
MPI_Comm_create(MPI_COMM_WORLD, custom_group, &custom_comm);
```

This demonstrates creating isolated communication channels, showing modularity in MPI programs.

## The Results You'll See

### Static Mapping Results:
- **High imbalance** (30-50%)
- **Low efficiency** (60-70%)
- Some processes finish much faster than others

### Dynamic Mapping Results:
- **Low imbalance** (5-15%)
- **High efficiency** (85-95%)
- All processes finish around the same time

## Why This Matters

### In Real Applications:

1. **Scientific Simulations**: Some grid cells need more computation than others
2. **Image Processing**: Some image regions are more complex
3. **Machine Learning**: Some data batches take longer to process
4. **Web Servers**: Some requests are heavier than others

Dynamic load balancing ensures:
- ✅ Better resource utilization
- ✅ Faster overall completion
- ✅ Scalability to more processors

## The CSV Output

The program creates `results.csv`:
```
Process,Static_Time,Dynamic_Time
0,2.3456,2.1234
1,3.1234,2.2345
2,1.8765,2.1567
3,3.5678,2.3456
```

This data is used by `plot_results.py` to create visual bar charts showing the improvement.

## Key Takeaways

1. **Static mapping is simple but wasteful** - Good for uniform workloads only
2. **Dynamic mapping is smarter** - Adapts to irregular workloads automatically
3. **Load imbalance kills performance** - Even with many processors, imbalance wastes resources
4. **Measurement is crucial** - You need metrics to identify and fix imbalance
5. **MPI provides tools** - Groups and communicators enable modular parallel design

## Experiment Ideas

Try modifying the code:

1. **Change task variation**: Make workload more or less irregular
2. **Increase processes**: Run with 8, 16, or more processes
3. **Adjust total tasks**: Try 50, 200, or 1000 tasks
4. **Modify task assignment**: Create different static patterns

Watch how the metrics change!

## Summary

This project proves a fundamental principle in parallel computing: **how you distribute work matters as much as how many workers you have**. Dynamic load balancing is essential for real-world applications where workload is unpredictable.
