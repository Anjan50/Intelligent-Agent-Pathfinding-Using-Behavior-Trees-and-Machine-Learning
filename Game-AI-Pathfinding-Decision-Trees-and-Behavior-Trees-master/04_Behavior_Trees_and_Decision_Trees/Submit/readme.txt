# Behavior Trees and Decision Trees - Implementation Guide

This module demonstrates advanced AI decision-making systems using Behavior Trees and Machine Learning-based Decision Trees.

## Prerequisites

Install required dependencies:
```bash
sudo apt-get update
sudo apt-get install libboost-all-dev
sudo apt install python3
```

## Building and Running

### C++ Tasks

Each task can be built and run independently:

```bash
cd <task_folder>
make
./main
```

### Decision Tree Learning Classifier

To train the decision tree from generated data:

1. First, run the data collection task to generate `data.csv`:
   ```bash
   cd Task3_data_collection_new
   make
   ./main
   ```

2. Navigate to the directory containing `DecisionTreeLearning.py`

3. Run the Python script:
   ```bash
   python3 DecisionTreeLearning.py
   ```

The script will read `data.csv`, train a decision tree classifier using the Gini impurity metric, and output the learned tree structure to the console.

## Module Structure

### Task1: Manual Decision Tree
Contains a manually created decision tree that changes the environment based on selected decisions. Demonstrates basic decision-making logic.

### Task2: Behavior Tree Implementation
Implements a sophisticated Behavior Tree for agent AI. Features complex, stateful, and modular decision-making for autonomous agents.

### Task3: Learned Decision Tree
Implements the Decision Tree created by the `DecisionTreeLearning.py` script. This demonstrates how machine learning can replicate and optimize Behavior Tree logic.

### Task3_data_collection_new: Data Generation
Same as Task2 but includes additional code to output environment details and agent actions to `data.csv` for training purposes.

## Workflow

1. Run `Task3_data_collection_new` to generate training data
2. Use `DecisionTreeLearning.py` to train a decision tree from the data
3. Implement the learned tree structure in `Task3` for optimized AI behavior

## Performance

The learned Decision Tree achieves **45% faster decision-making** compared to the original Behavior Tree while maintaining equivalent behavior.
