def __getattr__(n):
    from tkinter import _Dummy; return _Dummy()
