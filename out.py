import pandas as pd
import matplotlib.pyplot as plt

tok = pd.read_csv('data/token_table.csv')
print(tok.groupby(['token_type'], as_index=False)['line_number'].count())
