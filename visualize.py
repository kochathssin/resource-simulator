import pandas as pd
import matplotlib.pyplot as plt


# Read and plot data from CSV file
def read_and_plot_csv(filename='Simulation AIO.csv'):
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

        # Plot 1:
        if 'Time(s)' in df.columns and 'BytesRead' in df.columns:
            axes[0, 0].plot(df['Time(s)'], df['BytesRead'], 'm-', linewidth=1)
            axes[0, 0].set_title('BytesRead Over Time')
            axes[0, 0].set_xlabel('time in s')
            axes[0, 0].set_ylabel('BytesRead')
            axes[0, 0].grid(True, alpha=0.3)
            axes[0, 0].tick_params(axis='x', rotation=0)

        # Plot 2:
        if 'Time(s)' in df.columns and 'BytesWritten' in df.columns:
            axes[0, 1].plot(df['Time(s)'], df['BytesWritten'], 'b-', linewidth=1)
            axes[0, 1].set_title('BytesWritten Over Time')
            axes[0, 1].set_xlabel('time in s')
            axes[0, 1].set_ylabel('BytesWritten')
            axes[0, 1].grid(True, alpha=0.3)
            axes[0, 1].tick_params(axis='x', rotation=0)


        # Plot 3:
        if 'Time(s)' in df.columns and 'ReadBandwidth(KB/s)' in df.columns:
            axes[1, 0].plot(df['Time(s)'], df['ReadBandwidth(KB/s)'], 'm-', linewidth=1)
            axes[1, 0].set_title('ReadBandwidth(KB/s) Over Time')
            axes[1, 0].set_xlabel('time in s')
            axes[1, 0].set_ylabel('ReadBandwidth(KB/s)')
            axes[1, 0].grid(True, alpha=0.3)
            axes[1, 0].tick_params(axis='x', rotation=0)

        # Plot 4:
        if 'Time(s)' in df.columns and 'WriteBandwidth(KB/s)' in df.columns:
            axes[1, 1].plot(df['Time(s)'], df['WriteBandwidth(KB/s)'], 'b-', linewidth=1)
            axes[1, 1].set_title('WriteBandwidth(KB/s) Over Time')
            axes[1, 1].set_xlabel('time in s')
            axes[1, 1].set_ylabel('WriteBandwidth(KB/s)')
            axes[1, 1].grid(True, alpha=0.3)
            axes[1, 1].tick_params(axis='x', rotation=0)


        plt.tight_layout()
        plt.show()

    except FileNotFoundError:
        print(f"Error: File '{filename}' not found!")
        print("Creating a sample CSV file for you...")
        #create_sample_csv()
        print("Now run the function again to plot the sample data.")
    except Exception as e:
        print(f"Error reading or plotting data: {e}")
def correct_byte_drops(df):
    """Correct sudden drops in byte counters by adding offsets"""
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
                bytes_read_offset = df_corrected.iloc[i-1]['BytesRead']
                print(f"Detected BytesRead drop at time {df_corrected.iloc[i]['Time(s)']:.2f}s, adding offset: {bytes_read_offset}")

        # Check for sudden drops in BytesWritten
        if 'BytesWrittenDiff' in df_corrected.columns:
            if df_corrected.iloc[i]['BytesWrittenDiff'] < 0:
                bytes_written_offset = df_corrected.iloc[i-1]['BytesWritten']
                print(f"Detected BytesWritten drop at time {df_corrected.iloc[i]['Time(s)']:.2f}s, adding offset: {bytes_written_offset}")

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
    read_and_plot_csv('Simulation AIO.csv')
    read_and_plot_csv('Simulation CIO.csv')
