# usage: ctl_cli.sh <tooldir>   CLI controls for vv_inputs, coff_info, byte_compare/coff_info/pdb_types --help
PY=${PY:-python}  # 9.2.1 T9.1.c7: was a local interpreter path (D132)
D=$1; CFG=$2
echo "## vv_inputs --help (with a config that does not exist: must not load)"
$PY $D/vv_inputs.py --help --config nonexist.json >o.txt 2>e.txt; echo "rc=$? out_lines=$(wc -l <o.txt) first=$(head -1 o.txt) err=$(head -1 e.txt)"
echo "## vv_inputs --bogus"
$PY $D/vv_inputs.py --config "$CFG" --bogus >o.txt 2>e.txt; echo "rc=$? out_lines=$(wc -l <o.txt) err=$(head -1 e.txt)"
echo "## vv_inputs (default config): any line whose value is not ok|null"
$PY $D/vv_inputs.py --config "$CFG" >o.txt 2>e.txt; echo "rc=$? lines=$(wc -l <o.txt) non_ok_null=$(grep -cvE '^[a-z0-9_]+: (ok|null)$' o.txt)"
echo "## coff_info missing obj"
$PY $D/coff_info.py nonexist_dir/none.obj >o.txt 2>e.txt; echo "rc=$? err_last=$(tail -1 e.txt)"
for t in byte_compare coff_info pdb_types; do
  echo "## $t --help: has the Exit: line of the docstring"
  $PY $D/$t.py --help >o.txt 2>e.txt; echo "rc=$? lines=$(wc -l <o.txt) exit_line=$(grep -cE '^Exit|Exit 0 found' o.txt)"
done
rm -f o.txt e.txt
