import csv

class TreeNode:
    def __init__(self, feature_index=None, threshold=None, left=None, right=None, value=None):
        self.feature_index = feature_index  # Index of the feature to split on
        self.threshold = threshold  # Threshold value for the feature
        self.left = left  # Left child node
        self.right = right  # Right child node
        self.value = value  # Value if the node is a leaf node

class DecisionTreeClassifier:
    def __init__(self, max_depth=None):
        self.max_depth = max_depth  # Maximum depth of the tree
        self.root = None  # Root node of the tree

    def fit(self, X, y):
        self.root = self._build_tree(X, y, depth=0)

    def _build_tree(self, X, y, depth):
        num_samples = len(X)
        num_features = len(X[0]) if X else 0
        num_classes = len(set(y))

        # If the node should be a leaf node
        if depth == self.max_depth or num_classes == 1 or num_samples < 2:
            return TreeNode(value=max(set(y), key=y.count))

        # Find the best split
        best_split = self._find_best_split(X, y)

        # If no split is found, make it a leaf node
        if best_split is None:
            return TreeNode(value=max(set(y), key=y.count))

        feature_index, threshold = best_split

        # Split the data
        left_indices = [i for i, sample in enumerate(X) if sample[feature_index] <= threshold]
        right_indices = [i for i, sample in enumerate(X) if sample[feature_index] > threshold]

        left_child = self._build_tree([X[i] for i in left_indices], [y[i] for i in left_indices], depth + 1)
        right_child = self._build_tree([X[i] for i in right_indices], [y[i] for i in right_indices], depth + 1)

        return TreeNode(feature_index=feature_index, threshold=threshold, left=left_child, right=right_child)

    def _find_best_split(self, X, y):
        best_gini = float('inf')
        best_split = None
        num_samples = len(X)
        num_features = len(X[0]) if X else 0

        for feature_index in range(num_features):
            thresholds = set(sample[feature_index] for sample in X)

            for threshold in thresholds:
                left_indices = [i for i, sample in enumerate(X) if sample[feature_index] <= threshold]
                right_indices = [i for i, sample in enumerate(X) if sample[feature_index] > threshold]

                gini = self._gini_impurity([y[i] for i in left_indices], [y[i] for i in right_indices])

                if gini < best_gini:
                    best_gini = gini
                    best_split = (feature_index, threshold)

        return best_split

    def _gini_impurity(self, left_labels, right_labels):
        # Calculate the Gini impurity for a split
        num_left = len(left_labels)
        num_right = len(right_labels)
        total = num_left + num_right

        if total == 0:
            return 0

        p_left = num_left / total
        p_right = num_right / total

        gini_left = 1 - sum([(left_labels.count(c) / num_left) ** 2 for c in set(left_labels)])
        gini_right = 1 - sum([(right_labels.count(c) / num_right) ** 2 for c in set(right_labels)])

        gini = (p_left * gini_left) + (p_right * gini_right)

        return gini

    def predict(self, X):
        predictions = []
        for sample in X:
            predictions.append(self._predict_sample(sample, self.root))
        return predictions

    def _predict_sample(self, sample, node):
        if node.value is not None:
            return node.value

        if sample[node.feature_index] <= node.threshold:
            return self._predict_sample(sample, node.left)
        else:
            return self._predict_sample(sample, node.right)

    def print_tree(self):
        self._print_node(self.root)

    def _print_node(self, node, depth=0):
        if node is None:
            return

        if node.value is not None:
            print(f"{'  ' * depth}Predict: {node.value}")
            return

        print(f"{'  ' * depth}Feature {node.feature_index} <= {node.threshold}")
        self._print_node(node.left, depth + 1)
        print(f"{'  ' * depth}Feature {node.feature_index} > {node.threshold}")
        self._print_node(node.right, depth + 1)


def load_csv(file_path):
    X = []
    y = []

    with open(file_path, 'r') as csvfile:
        csvreader = csv.reader(csvfile)
        header = next(csvreader)  # Read the header

        for row in csvreader:
            X.append(list(map(int, row[:-1])))  # Convert features to integers
            y.append(int(row[-1]))  # Convert target to integer

    return X, y


if __name__ == '__main__':
    file_path = "data.csv"
    X_train, y_train = load_csv(file_path)

    print("X:", X_train[0])
    print("y:", y_train[0])
    
    tree = DecisionTreeClassifier(max_depth=5)
    tree.fit(X_train, y_train)

    tree.print_tree()