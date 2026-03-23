# -*- coding: utf-8 -*-
import networkx as nx
import matplotlib.pyplot as plt
import sys
import argparse

def read_graph_file(filename):
    """Read graph file"""
    with open(filename, 'r', encoding='utf-8') as f:
        lines = f.readlines()
    
    is_directed = 'directed' in lines[0].lower()
    G = nx.DiGraph() if is_directed else nx.Graph()
    
    for line in lines[1:]:
        line = line.strip()
        if not line or line.startswith('#'):
            continue
        
        parts = line.split()
        if len(parts) >= 2:
            v1, v2 = parts[0], parts[1]
            weight = float(parts[2]) if len(parts) > 2 else 1.0
            G.add_edge(v1, v2, weight=weight)
    
    return G, is_directed

def read_path_file(filename):
    """Read path file"""
    try:
        with open(filename, 'r', encoding='utf-8') as f:
            content = f.read().strip()
            if '->' in content:
                path = [v.strip() for v in content.split('->')]
                return path
    except:
        pass
    return None

def read_mst_file(filename):
    """Read MST edges file"""
    mst_edges = []
    try:
        with open(filename, 'r', encoding='utf-8') as f:
            for line in f:
                parts = line.strip().split()
                if len(parts) >= 2:
                    v1, v2 = parts[0], parts[1]
                    weight = float(parts[2]) if len(parts) > 2 else 1.0
                    mst_edges.append((v1, v2, weight))
    except:
        pass
    return mst_edges

def visualize_graph(G, is_directed, output_file='graph.png', highlight_path=None, highlight_mst=None):
    """Visualize graph with optional path or MST highlighting"""
    plt.figure(figsize=(14, 10))
    
    pos = nx.spring_layout(G, k=2, iterations=50, seed=42)
    
    # Node colors
    node_colors = ['lightblue'] * len(G.nodes())
    node_sizes = [1500] * len(G.nodes())
    
    # Highlight path nodes (for Dijkstra)
    if highlight_path:
        node_list = list(G.nodes())
        for i, node in enumerate(node_list):
            if node in highlight_path:
                node_colors[i] = 'lightcoral'
                node_sizes[i] = 2000
    
    # Highlight MST nodes (all connected nodes)
    if highlight_mst:
        node_list = list(G.nodes())
        mst_nodes = set()
        for v1, v2, _ in highlight_mst:
            mst_nodes.add(v1)
            mst_nodes.add(v2)
        for i, node in enumerate(node_list):
            if node in mst_nodes:
                node_colors[i] = 'lightgreen'
                node_sizes[i] = 1800
    
    nx.draw_networkx_nodes(G, pos, 
                          node_color=node_colors,
                          node_size=node_sizes,
                          alpha=0.9,
                          edgecolors='darkblue',
                          linewidths=3)
    
    nx.draw_networkx_labels(G, pos, 
                           font_size=16,
                           font_weight='bold',
                           font_family='Arial')
    
    edges = G.edges()
    
    # Separate edges for different highlighting
    path_edges = []
    mst_edges_set = set()
    normal_edges = []
    
    if highlight_path:
        path_edges_list = set()
        for i in range(len(highlight_path) - 1):
            path_edges_list.add((highlight_path[i], highlight_path[i+1]))
        
        for edge in edges:
            if edge in path_edges_list:
                path_edges.append(edge)
            else:
                normal_edges.append(edge)
    
    elif highlight_mst:
        # Create set of MST edges (both directions for undirected)
        for v1, v2, w in highlight_mst:
            mst_edges_set.add((v1, v2))
            if not is_directed:
                mst_edges_set.add((v2, v1))
        
        for edge in edges:
            if edge in mst_edges_set:
                path_edges.append(edge)  # MST edges go to "path_edges" for highlighting
            else:
                normal_edges.append(edge)
    else:
        normal_edges = list(edges)
    
    # Draw normal edges (gray/colored based on weight)
    if normal_edges:
        weights_normal = [G[u][v]['weight'] for u, v in normal_edges]
        edge_colors_normal = []
        for w in weights_normal:
            if w <= 2:
                edge_colors_normal.append('green')
            elif w <= 5:
                edge_colors_normal.append('blue')
            else:
                edge_colors_normal.append('orange')
        
        nx.draw_networkx_edges(G, pos,
                              edgelist=normal_edges,
                              arrows=is_directed,
                              arrowsize=20,
                              arrowstyle='->',
                              edge_color=edge_colors_normal,
                              width=2,
                              alpha=0.3,
                              connectionstyle='arc3,rad=0.1')
    
    # Draw highlighted edges (path or MST)
    if path_edges:
        color = 'red' if highlight_path else 'green'
        width = 4 if highlight_path else 5
        
        nx.draw_networkx_edges(G, pos,
                              edgelist=path_edges,
                              arrows=is_directed,
                              arrowsize=25,
                              arrowstyle='-|>' if is_directed else '-',
                              edge_color=color,
                              width=width,
                              alpha=1.0,
                              connectionstyle='arc3,rad=0.1')
    
    # Edge weights
    edge_labels = nx.get_edge_attributes(G, 'weight')
    edge_labels = {k: f'{v:.1f}' for k, v in edge_labels.items()}
    nx.draw_networkx_edge_labels(G, pos, 
                                 edge_labels,
                                 font_size=11,
                                 font_color='darkred' if highlight_path else 'darkgreen' if highlight_mst else 'black',
                                 font_weight='bold')
    
    # Title
    graph_type = 'Directed' if is_directed else 'Undirected'
    title = f"Graph ({graph_type})"
    
    if highlight_path:
        title += f"\nShortest Path: {' -> '.join(highlight_path)}"
        path_length = sum(G[highlight_path[i]][highlight_path[i+1]]['weight'] 
                         for i in range(len(highlight_path)-1))
        title += f" (Length: {path_length:.1f})"
    
    if highlight_mst:
        total_weight = sum(w for _, _, w in highlight_mst)
        title += f"\nMinimum Spanning Tree"
        title += f"\nEdges: {len(highlight_mst)}, Total Weight: {total_weight:.1f}"
    
    plt.title(title, fontsize=18, fontweight='bold', color='darkblue')
    plt.axis('off')
    plt.tight_layout()
    
    plt.savefig(output_file, dpi=300, bbox_inches='tight', 
                facecolor='white', edgecolor='none')
    print(f"SUCCESS: Graph saved to {output_file}")
    
    # Auto-open file instead of showing window
    import os
    try:
        if os.name == 'nt':
            os.system(f'start {output_file}')
        elif os.name == 'posix':
            os.system(f'xdg-open {output_file}')
    except:
        pass
    
    plt.close('all')

def print_graph_info(G, path=None, mst=None):
    """Print graph information"""
    print("\n" + "="*60)
    print("GRAPH INFORMATION")
    print("="*60)
    print(f"Nodes: {G.number_of_nodes()}")
    print(f"Edges: {G.number_of_edges()}")
    print(f"Vertices: {', '.join(G.nodes())}")
    
    if path:
        print(f"\nHighlighted Path: {' -> '.join(path)}")
        if len(path) > 1:
            try:
                path_length = sum(G[path[i]][path[i+1]]['weight'] 
                                 for i in range(len(path)-1))
                print(f"Path Length: {path_length:.1f}")
            except:
                pass
    
    if mst:
        total_weight = sum(w for _, _, w in mst)
        print(f"\nMinimum Spanning Tree:")
        print(f"  MST Edges: {len(mst)}")
        print(f"  Total Weight: {total_weight:.1f}")
    
    print("="*60 + "\n")

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description='Graph Visualization')
    parser.add_argument('input_file', help='Input graph file')
    parser.add_argument('output_file', nargs='?', default='graph.png', help='Output image file')
    parser.add_argument('path_file', nargs='?', help='Path file (for Dijkstra)')
    parser.add_argument('--mst', help='MST edges file')
    
    args = parser.parse_args()
    
    try:
        # Read graph
        G, is_directed = read_graph_file(args.input_file)
        
        # Read path or MST if provided
        highlight_path = None
        highlight_mst = None
        
        if args.path_file:
            highlight_path = read_path_file(args.path_file)
        
        if args.mst:
            highlight_mst = read_mst_file(args.mst)
        
        # Print info
        print_graph_info(G, highlight_path, highlight_mst)
        
        # Visualize
        output = args.output_file if args.output_file != args.path_file else 'graph.png'
        visualize_graph(G, is_directed, output, highlight_path, highlight_mst)
        
    except FileNotFoundError as e:
        print(f"ERROR: File not found - {e}")
    except Exception as e:
        print(f"ERROR: {e}")
        import traceback
        traceback.print_exc()
