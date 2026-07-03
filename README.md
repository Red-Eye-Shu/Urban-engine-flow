# Urban Flow AI Engine

A terminal-based AI agent that leverages LLM tool-calling to analyze, simulate, and optimize urban traffic networks using high-performance graph algorithms.

## Architecture Overview

The system consists of a hybrid architecture designed for speed and flexibility:
* **C++ Graph Core:** Handles heavy network computations and optimization algorithms.
* **Python Subprocess Bridge:** Facilitates communication between the C++ engine and the LLM agent.
* **LLM Tool-Calling Agent:** Interprets natural language queries, reasons over network states, and invokes the C++ core tools.
* **OSMnx Integration:** Downloads and constructs real-world road network graphs from OpenStreetMap.

## Key Features & Algorithms

* **Shortest Path Routing:** Dijkstra's algorithm for vehicle routing and travel time estimation.
* **Maximum Flow / Bottleneck Analysis:** Ford-Fulkerson and Dinic’s algorithms to calculate maximum network capacity.
* **Critical Link Identification:** Minimum-Cut (Min-Cut) partition to isolate structural bottlenecks and vulnerable points in city infrastructure.
* **Real-World Topologies:** Direct ingestion of geographic street data via OSMnx.

