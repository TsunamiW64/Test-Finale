import pandas as pd
import matplotlib.pyplot as plt

# === LETTURA CSV ===
file = r"C:/Users/Esame/testfinale"

df = pd.read_csv(file, comment="#")

# Colonne corrette
col_time = "_time"
col_value = "_value"
col_entity = "entity_id"

# Conversioni
df[col_time] = pd.to_datetime(df[col_time], errors="coerce")
df[col_value] = pd.to_numeric(df[col_value], errors="coerce")

# Filtra i sensori accelerometro
sx = df[df[col_entity] == "fridge_black_accel_x"]
sy = df[df[col_entity] == "fridge_black_accel_y"]
sz = df[df[col_entity] == "fridge_black_accel_z"]

# === CREA UNA SOLA FINESTRA CON 3 GRAFICI ===
plt.figure(figsize=(14, 10))

# --- X ---
plt.subplot(3, 1, 1)
plt.plot(sx[col_time], sx[col_value], color="#1f77b4")
plt.title("Accelerometro X")
plt.ylabel("Valore (m/s²)")
plt.grid(True, linestyle="--", alpha=0.3)
plt.ylim(sx[col_value].min(), sx[col_value].max())

# --- Y ---
plt.subplot(3, 1, 2)
plt.plot(sy[col_time], sy[col_value], color="#ff7f0e")
plt.title("Accelerometro Y")
plt.ylabel("Valore (m/s²)")
plt.grid(True, linestyle="--", alpha=0.3)
plt.ylim(sy[col_value].min(), sy[col_value].max())

# --- Z ---
plt.subplot(3, 1, 3)
plt.plot(sz[col_time], sz[col_value], color="#2ca02c")
plt.title("Accelerometro Z")
plt.xlabel("Tempo")
plt.ylabel("Valore (m/s²)")
plt.grid(True, linestyle="--", alpha=0.3)
plt.ylim(sz[col_value].min(), sz[col_value].max())

plt.tight_layout()
plt.show()