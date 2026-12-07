import numpy as np

def parse(s):
  parts = s.strip().split(",")
  return (int(parts[0]), int(parts[1]))

def main():
  lines = []
  while True:
    try:
      line = input().strip()
      if line:
        lines.append(line)
    except EOFError:
      break

  name2idx = {}
  idx = 0
  for line in lines:
    toks = line.split()
    keys = []
    if "at" in toks:
      keys.append(toks[0])
    elif "between" in toks:
      keys.append(toks[0])
      keys.append(toks[3])
      keys.append(toks[5])
    else:
      keys.append(toks[0])
      keys.append(toks[-1])
    for key in keys:
      if key in name2idx:
        continue
      name2idx[key] = idx
      idx += 1

  nrow = 2 * len(lines)
  ncol = 2 * len(name2idx)
  A = np.zeros((nrow, ncol))
  b = np.zeros((nrow,))

  for i, line in enumerate(lines):
    toks = line.split()
    if "at" in toks:
      key = toks[0]
      pt = parse(toks[-1])
      idx = name2idx[key]
      A[2*i, 2*idx] = 1
      b[2*i] = pt[0]
      A[2*i+1, 2*idx+1] = 1
      b[2*i+1] = pt[1]
    elif "between" in toks:
      key1 = toks[0]
      idx1 = name2idx[key1]
      key2 = toks[3]
      idx2 = name2idx[key2]
      key3 = toks[5]
      idx3 = name2idx[key3]
      A[2*i, 2*idx1] = 2
      A[2*i+1, 2*idx1+1] = 2
      A[2*i, 2*idx2] = -1
      A[2*i+1, 2*idx2+1] = -1 
      A[2*i, 2*idx3] = -1
      A[2*i+1, 2*idx3+1] = -1
    else:
      key1 = toks[0]
      idx1 = name2idx[key1]
      key2 = toks[-1]
      idx2 = name2idx[key2]
      delta = parse(toks[2])
      A[2*i, 2*idx1] = 1
      A[2*i+1, 2*idx1+1] = 1
      A[2*i, 2*idx2] = -1
      A[2*i+1, 2*idx2+1] = -1
      b[2*i] = delta[0]
      b[2*i+1] = delta[1]

  x = np.linalg.lstsq(A, b)[0]
  idx = name2idx["X"]
  
  print(",".join(map(str, map(round, x[2*idx:2*idx+2]))))

if __name__ == "__main__":
  main()
