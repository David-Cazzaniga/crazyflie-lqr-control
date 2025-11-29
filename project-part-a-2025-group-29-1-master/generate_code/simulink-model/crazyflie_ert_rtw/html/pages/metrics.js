function CodeMetrics() {
	 this.metricsArray = {};
	 this.metricsArray.var = new Array();
	 this.metricsArray.fcn = new Array();
	 this.metricsArray.var["crazyflie_DW"] = {file: "C:\\BitcrazeSharedFolder\\project-part-a-2025-group-29-1\\generate_code\\simulink-model\\crazyflie_ert_rtw\\crazyflie.c",
	size: 24};
	 this.metricsArray.var["crazyflie_U"] = {file: "C:\\BitcrazeSharedFolder\\project-part-a-2025-group-29-1\\generate_code\\simulink-model\\crazyflie_ert_rtw\\crazyflie.c",
	size: 88};
	 this.metricsArray.var["crazyflie_Y"] = {file: "C:\\BitcrazeSharedFolder\\project-part-a-2025-group-29-1\\generate_code\\simulink-model\\crazyflie_ert_rtw\\crazyflie.c",
	size: 56};
	 this.metricsArray.fcn["atan2"] = {file: "C:\\Program Files\\MATLAB\\R2024b\\polyspace\\verifier\\cxx\\include\\include-libc\\bits\\mathcalls.h",
	stack: 0,
	stackTotal: 0};
	 this.metricsArray.fcn["crazyflie.c:crazyflie_norm"] = {file: "C:\\BitcrazeSharedFolder\\project-part-a-2025-group-29-1\\generate_code\\simulink-model\\crazyflie_ert_rtw\\crazyflie.c",
	stack: 44,
	stackTotal: 44};
	 this.metricsArray.fcn["crazyflie_initialize"] = {file: "C:\\BitcrazeSharedFolder\\project-part-a-2025-group-29-1\\generate_code\\simulink-model\\crazyflie_ert_rtw\\crazyflie.c",
	stack: 0,
	stackTotal: 0};
	 this.metricsArray.fcn["crazyflie_step"] = {file: "C:\\BitcrazeSharedFolder\\project-part-a-2025-group-29-1\\generate_code\\simulink-model\\crazyflie_ert_rtw\\crazyflie.c",
	stack: 136,
	stackTotal: 136};
	 this.metricsArray.fcn["crazyflie_terminate"] = {file: "C:\\BitcrazeSharedFolder\\project-part-a-2025-group-29-1\\generate_code\\simulink-model\\crazyflie_ert_rtw\\crazyflie.c",
	stack: 0,
	stackTotal: 0};
	 this.metricsArray.fcn["fabs"] = {file: "C:\\Program Files\\MATLAB\\R2024b\\polyspace\\verifier\\cxx\\include\\include-libc\\bits\\mathcalls.h",
	stack: 0,
	stackTotal: 0};
	 this.metricsArray.fcn["sqrt"] = {file: "C:\\Program Files\\MATLAB\\R2024b\\polyspace\\verifier\\cxx\\include\\include-libc\\bits\\mathcalls.h",
	stack: 0,
	stackTotal: 0};
	 this.getMetrics = function(token) { 
		 var data;
		 data = this.metricsArray.var[token];
		 if (!data) {
			 data = this.metricsArray.fcn[token];
			 if (data) data.type = "fcn";
		 } else { 
			 data.type = "var";
		 }
	 return data; }; 
	 this.codeMetricsSummary = '<a href="javascript:void(0)" onclick="return postParentWindowMessage({message:\'gotoReportPage\', pageName:\'crazyflie_metrics\'});">Global Memory: 168(bytes) Maximum Stack: 136(bytes)</a>';
	}
CodeMetrics.instance = new CodeMetrics();
