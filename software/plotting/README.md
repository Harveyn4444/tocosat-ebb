# Plotting
Here is useful code to plot and view CSV data.



## Creating a virtual environment
go to main directory you want your python project in and then type:

```
python3 -m venv venv
```

to activate it use:
```
cd venv
source bin/activate
```

deactivate:
```
deactivate
```

### requirements.txt
A text file which includes all of the libraries you installed using the venv and is used to reinstall them on other machines/projects

```
pip freeze > requirements.txt
```
Install:
```
pip install -r requirements.txt
```

