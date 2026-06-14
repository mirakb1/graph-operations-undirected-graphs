#include <iostream>
using namespace std;

class Edge {
public:
	int v1;
	int v2;
	int weight;
};

class Node {
public:
	int vertex;
	int weight;
	Node* next;

};
class Graph {
private:
	int noOfNodes;
	int NoOfEdges;
	int** matrix;
	Edge* edges;
	Node** list;

public:
	Graph() {
		noOfNodes = 0;
		NoOfEdges = 0;
		matrix = NULL;
		edges = NULL;
		list = NULL;

	}
	~Graph() {
		if (matrix != NULL) {
			for (int i = 0; i <= noOfNodes; i++)
				delete[] matrix[i];
			delete[] matrix;
		}
		if (edges != NULL) {
			delete[]edges;
		}
		if (list != NULL) {
			for (int i = 0; i <= noOfNodes; i++) {
				Node* p = list[i];
				while (p != NULL) {
					Node* next = p->next;
					delete p;
					p = next;
				}
			}
			delete[] list;
		}
	}
	void InputGraph(string name) {
		cout << "Please enter the number of nodes in graph " << name << ":"<< endl;
		cin >> noOfNodes;
		cout << "Please enter the number of edges in graph " << name << ":" << endl;
		cin >> NoOfEdges;
		matrix = new int* [noOfNodes + 1];
		edges = new Edge[NoOfEdges];
		list = new Node * [noOfNodes + 1];

		for (int i = 0; i <= noOfNodes; i++) {
			matrix[i] = new int[noOfNodes + 1];
			for (int j = 0; j <= noOfNodes; j++)
				matrix[i][j] = 0;
		}

		for (int i = 0; i <= noOfNodes; i++) {
			list[i] = NULL;
		}

		for (int i = 0; i < NoOfEdges; i++) {
			int u, v, w;
			cout << "Enter edge" << i + 1 << " and its weight in the order (vertex1 vertex2 weight): ";
			cin >> u >> v >> w;
			matrix[u][v] = w;
			matrix[v][u] = w;

			edges[i].v1 = u;
			edges[i].v2 = v;
			edges[i].weight = w;

			Node* n1 = new Node;
			n1->vertex = v;
			n1->weight = w;
			n1->next = list[u];
			list[u] = n1;

			Node* n2 = new Node;
			n2->vertex = u;
			n2->weight = w;
			n2->next = list[v];
			list[v] = n2;
		}
	}

	void PrintMatrix() {
		cout << " Martix is:" << endl;
		for (int i = 1; i <= noOfNodes; i++) {
			for (int j = 1; j <= noOfNodes; j++)
				cout << matrix[i][j] << "\t";
			cout << endl;
		}
		cout << "The edges are:\n";
		for (int i = 1; i <= noOfNodes; i++) {
			for (int j = 1; j <= noOfNodes; j++) {
				if (matrix[i][j] != 0) {
					cout << "Edge (" << i << "," << j << ") has the weight of " << matrix[i][j] << endl;
				}
			}
		}
	}

	void PrintEdges() {
		cout << "Array of objects is:\n";

		for (int i = 0; i < NoOfEdges; i++) {
			cout << i <<"\t";
		}
		cout <<endl;

		for (int i = 0; i < NoOfEdges; i++) {
			cout << "V1:" << edges[i].v1 <<"\t";
		}
		cout << endl;

		for (int i = 0; i < NoOfEdges; i++) {
			cout << "V2:" << edges[i].v2 << "\t";
		}
		cout << endl;

		for (int i = 0; i < NoOfEdges; i++) {
			cout << "W:" << edges[i].weight << "\t";
		}
		cout << endl;

		cout << "The edges are:\n";
		for (int i = 0; i < NoOfEdges; i++) {
			cout << "Edge (" << edges[i].v1 << "," << edges[i].v2 << ") has the weight of " << edges[i].weight << endl;
			cout << "Edge (" << edges[i].v2 << "," << edges[i].v1 << ") has the weight of " << edges[i].weight << endl;
		}
	}

	void printList() {
		cout << "Array of linked list is: \n";
		for (int i = 1; i <= noOfNodes; i++) {
			cout << i << " -> ";
			Node* p = list[i];
			while (p != NULL) {
				cout << "V:" << p->vertex;
				cout << "  w:" << p->weight;
				if (p->next != NULL)
					cout << " -> ";
				p = p->next;
			}
			cout << endl;
		}
		cout << "The edges are:\n";
		for (int i = 1; i <= noOfNodes; i++) {
			Node* p = list[i];
			while (p != NULL) {
				cout << "Edge (" << i << "," << p->vertex << ") has the weight of " << p->weight << endl;
				p = p->next;
			}
		}
	}
	void intersection(const Graph& second) {
		cout << "The intersection between the graphs has the edges:"<<endl;
		bool found = false;
		int size;
		if (noOfNodes < second.noOfNodes)
			size = noOfNodes;
		else
			size = second.noOfNodes;

		for (int i = 1; i <= size; i++)
		{
			for (int j = i + 1; j <= size; j++) {
				if (matrix[i][j] != 0 && second.matrix[i][j] != 0 && matrix[i][j] == second.matrix[i][j]) {
					cout << "(" << i << "," << j << ")" << endl;
					found = true;
				}
			}
		}
		if (!found) {
			cout << "no intersection between the graphs"<<endl;
		}
	}

	void Union(const Graph& second) {
		cout << "The union of the two graphs has the edges:" << endl;
		bool found = false;
		for (int i = 1; i <= noOfNodes; i++)
		{
			for (int j = i + 1; j <= noOfNodes; j++) {
				if (matrix[i][j] != 0 ) {
					cout << "(" << i << "," << j << ")" << endl;
					found = true;
				}
			}
		}
		for (int i = 1; i <= second.noOfNodes; i++) {
			for (int j = i + 1; j <= second.noOfNodes; j++) {
				if (second.matrix[i][j] != 0) {
					if (i <= noOfNodes && j <= noOfNodes && matrix[i][j] != 0) {
						continue;
					}
					cout << "(" << i << "," << j << ")" << endl;
					found = true;
				}
			}
		}
		if (!found)
			cout << "Union is empty"<<endl;
	}
	bool isSubGraphOf(const Graph& second) {
		if (noOfNodes > second.noOfNodes)
			return false;

		for (int i = 1; i <= noOfNodes; i++) {
			for (int j = i + 1; j <= noOfNodes; j++) {
				if (matrix[i][j] != 0) {
					if (second.matrix[i][j] == 0)
						return false;
					if (second.matrix[i][j] != matrix[i][j])
						return false;
				}
			}
		}
		return true;
	}
	void highestDegree(string name) {
		int maxDegree = -1;
		for (int i = 1; i <= noOfNodes; i++) {
			int degree = 0;
			Node* p = list[i];
			while (p != NULL) {
				degree++;
				p = p->next;
				
			}
			if (degree > maxDegree)
				maxDegree = degree;
		}
		cout << "The vertex (vertices) with the highest degree in graph "
			<< name << ": ";

		for (int i = 1; i <= noOfNodes; i++) {
			int degree = 0;
			Node* p = list[i];
			while (p != NULL) {
				degree++;
				p = p->next;

			}
			if (degree == maxDegree)
				cout << i<<"  ";
		}
		cout << " with the degree of " << maxDegree << endl;
	}
	bool equality(const Graph& second) {
		if (noOfNodes != second.noOfNodes)
			return false;
		for (int i = 1; i <= noOfNodes; i++) {
			for (int j = i + 1; j <= noOfNodes; j++) {
				if (matrix[i][j] != second.matrix[i][j])
					return false;
			}
		}
		return true;
	}
};
int main() {

	Graph gA, gB;

	gA.InputGraph("A");
	gB.InputGraph("B");

	int choice = 0;

	while (choice != 14) {

		cout << "\nPlease select one of the following:\n";
		cout << "1-Outpuy graph A from the array of lists\n";
		cout << "2-Output graph A from the matrix\n";
		cout << "3-Output graph A from the array of structures/objects\n";
		cout << "4-Output graph B from the array of lists\n";
		cout << "5-Output graph B from the matrix\n";
		cout << "6-Output graph B from the array of structures/objects\n";
		cout << "7-The intersection between both graphs\n";
		cout << "8-The union of the two graphs\n";
		cout << "9-Is graph (A) a subgraph of graph (B)?\n";
		cout << "10-Is graph (B) a subgraph of graph (A)?\n";
		cout << "11-Display the vertex (vertices) with the highest degree from graph A\n";
		cout << "12-Display the vertex (vertices) with the hghest degree from graph B\n";
		cout << "13-Are the graphs equal (the same graph)?\n";
		cout << "14-Exit program\n";

		cout << "enter your choice: ";
		cin >> choice;
		if (choice == 1) {
			gA.printList();
		}
		else if (choice == 2) {
			gA.PrintMatrix();
		}
		else if (choice == 3) {
			gA.PrintEdges();
		}
		else if (choice == 4) {
			gB.printList();
		}
		else if (choice == 5) {
			gB.PrintMatrix();
		}
		else if (choice == 6) {
			gB.PrintEdges();
		}
		else if (choice == 7) {
			gA.intersection(gB);
		}
		else if (choice == 8) {
			gA.Union(gB);
		}
		else if (choice == 9) {
			if (gA.isSubGraphOf(gB))
				cout << "Graph A is a subgraph of Graph B\n";
			else
				cout << "Graph A is NOT a subgraph of Graph B\n";
		}
		else if (choice == 10) {
			if (gB.isSubGraphOf(gA))
				cout << "Graph B is a subgraph of Graph A\n";
			else
				cout << "Graph B is NOT a subgraph of Graph A\n";
		}
		else if (choice == 11) {
			gA.highestDegree("A");
		}
		else if (choice == 12) {
			gB.highestDegree("B");
		}
		else if (choice == 13) {
			if (gA.equality(gB))
				cout << "The two graphs are equal (the same graph)\n";
			else
				cout << "The two graphs are not equal (not the same graph)\n";
		}
		else if (choice == 14) {
			cout << "Exiting program\n";
		}
		else {
			cout << "invalid choice, try again\n";
		}
	}
}