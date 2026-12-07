import torch,time
torch.set_num_threads(1)
N=128;K=64;d=128;L=10;h=8
S=N+(N-K)  # tokens: n magnitudes + n-k syndrome bits
layer=torch.nn.TransformerEncoderLayer(d,h,4*d,0.0,batch_first=True)
enc=torch.nn.TransformerEncoder(layer,L).eval()
emb=torch.nn.Linear(1,d)
mask=(torch.rand(S,S)<0.1)
for B in (1,64):
  x=torch.randn(B,S,1)
  with torch.no_grad():
    for _ in range(3): enc(emb(x),mask=mask)
    t=time.time();n=5
    for _ in range(n): enc(emb(x),mask=mask)
  dt=(time.time()-t)/n/B
  print(B,"us/frame",dt*1e6)
