"""
I/O visualization: reads CSV files containing I/O simulation data and creates visualization plots
for bytes read/written and transfer rates over time.
"""

import pandas as pd
import matplotlib.pyplot as plt


# Read and plot data from CSV file
def read_and_plot_csv(filename='Simulation AIO.csv'):
    """
    Reads CSV file and creates I/O performance plots
    Arguments:
        filename (str): Path to CSV file containing I/O data
    CSV columns:
        Time(s): Time in seconds
        BytesRead: Bytes read in MB
        BytesWritten: Bytes written in MB
        ReadBandwidth(KB/s): Read transfer rate
        WriteBandwidth(KB/s): Write transfer rate
    """

    try:
        df = pd.read_csv(filename)
        df = correct_byte_drops(df)
        print(f"Data loaded successfully from {filename}")
        print(f"Shape: {df.shape}")
        print(f"Columns: {list(df.columns)}")
        print("\nFirst few rows:")
        print(df.head())

        # Create a new figure window with 4 subplots
        fig, axes = plt.subplots(2, 2, figsize=(12, 8))

        # Plot 1: BytesRead Over Time
        if 'Time(s)' in df.columns and 'BytesRead' in df.columns:
            axes[0, 0].plot(df['Time(s)'], df['BytesRead'], 'm-', linewidth=1)
            axes[0, 0].set_title('Bytes read over time')
            axes[0, 0].set_xlabel('time in s')
            axes[0, 0].set_ylabel('Bytes read in MB')
            axes[0, 0].grid(True, alpha=0.3)
            axes[0, 0].tick_params(axis='x', rotation=0)

        # Plot 2: BytesWritten Over Time
        if 'Time(s)' in df.columns and 'BytesWritten' in df.columns:
            axes[0, 1].plot(df['Time(s)'], df['BytesWritten'], 'b-', linewidth=1)
            axes[0, 1].set_title('Bytes written over time')
            axes[0, 1].set_xlabel('time in s')
            axes[0, 1].set_ylabel('Bytes written in MB')
            axes[0, 1].grid(True, alpha=0.3)
            axes[0, 1].tick_params(axis='x', rotation=0)

        # Plot 3: ReadTransferRate(MB/s) Over Time
        if 'Time(s)' in df.columns and 'ReadBandwidth(KB/s)' in df.columns:
            axes[1, 0].plot(df['Time(s)'], df['ReadBandwidth(KB/s)'], 'm-', linewidth=1)
            axes[1, 0].set_title('Read transfer rate (MB/s) over time')
            axes[1, 0].set_xlabel('time in s')
            axes[1, 0].set_ylabel('Read transfer rate (MB/s)')
            axes[1, 0].grid(True, alpha=0.3)
            axes[1, 0].tick_params(axis='x', rotation=0)

        # Plot 4: WriteTransferRate(MB/s) Over Time
        if 'Time(s)' in df.columns and 'WriteBandwidth(KB/s)' in df.columns:
            axes[1, 1].plot(df['Time(s)'], df['WriteBandwidth(KB/s)'], 'b-', linewidth=1)
            axes[1, 1].set_title('Write Transfer rate (MB/s) over time')
            axes[1, 1].set_xlabel('time in s')
            axes[1, 1].set_ylabel('Write transfer rate (MB/s)')
            axes[1, 1].grid(True, alpha=0.3)
            axes[1, 1].tick_params(axis='x', rotation=0)

        plt.tight_layout()
        plt.show()

    except FileNotFoundError:
        print("Error: File '{filename}' not found!")
    except Exception as e:
        print(f"Error reading or plotting data: {e}")


def correct_byte_drops(df):
    """
    Corrects sudden drops in byte counters by adding offsets
    Arguments:
        df (pd.DataFrame): DataFrame with BytesRead/BytesWritten columns
    Returns:
        pd.DataFrame: Corrected DataFrame with monotonic byte counters
    Note:
        Handles counter resets by maintaining cumulative offsets

    """
    df_corrected = df.copy()

    # Calculate differences between consecutive samples
    if 'BytesRead' in df_corrected.columns:
        df_corrected['BytesReadDiff'] = df_corrected['BytesRead'].diff()
    if 'BytesWritten' in df_corrected.columns:
        df_corrected['BytesWrittenDiff'] = df_corrected['BytesWritten'].diff()

    bytes_read_offset = 0
    bytes_written_offset = 0

    for i in range(1, len(df_corrected)):
        # Check for sudden drops in BytesRead
        if 'BytesReadDiff' in df_corrected.columns:
            if df_corrected.iloc[i]['BytesReadDiff'] < 0:
                bytes_read_offset = df_corrected.iloc[i - 1]['BytesRead']

        # Check for sudden drops in BytesWritten
        if 'BytesWrittenDiff' in df_corrected.columns:
            if df_corrected.iloc[i]['BytesWrittenDiff'] < 0:
                bytes_written_offset = df_corrected.iloc[i - 1]['BytesWritten']

        # Add offsets
        if 'BytesRead' in df_corrected.columns:
            df_corrected.at[i, 'BytesRead'] = df_corrected.iloc[i]['BytesRead'] + bytes_read_offset
        if 'BytesWritten' in df_corrected.columns:
            df_corrected.at[i, 'BytesWritten'] = df_corrected.iloc[i]['BytesWritten'] + bytes_written_offset

    # Clean up temporary columns
    cols_to_drop = ['BytesReadDiff', 'BytesWrittenDiff']
    df_corrected = df_corrected.drop(columns=[col for col in cols_to_drop if col in df_corrected.columns])

    return df_corrected


if __name__ == "__main__":
    # Plot I/O Simulation data from CSV files
    read_and_plot_csv('Simulation AIO.csv')
    read_and_plot_csv('Simulation BIO.csv')
    read_and_plot_csv('Simulation CIO.csv')
